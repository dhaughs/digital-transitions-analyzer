#include "DigitalTransitionsAnalyzer.h"
#include "DigitalTransitionsAnalyzerResults.h"
#include "DigitalTransitionsAnalyzerSettings.h"

#include <AnalyzerChannelData.h>
#include <AnalyzerHelpers.h>

#include <thread>
#include <chrono>

DigitalTransitionsAnalyzer::DigitalTransitionsAnalyzer()
    : Analyzer2()
{
    mSettings.reset( new DigitalTransitionsAnalyzerSettings() );
    SetAnalyzerSettings( mSettings.get() );

    // Enables FrameV2 output (nice table columns in Logic 2)
    UseFrameV2();
}

DigitalTransitionsAnalyzer::~DigitalTransitionsAnalyzer() = default;

void DigitalTransitionsAnalyzer::SetupResults()
{
    mResults.reset( new DigitalTransitionsAnalyzerResults( this, mSettings.get() ) );
    SetAnalyzerResults( mResults.get() );

    mResults->AddChannelBubblesWillAppearOn( mSettings->mInputChannel );
}

void DigitalTransitionsAnalyzer::WorkerThread()
{
    mInput = GetAnalyzerChannelData( mSettings->mInputChannel );
    if( mInput == nullptr )
        return;

    // Jump to first edge
    mInput->AdvanceToNextEdge();

    const double sample_rate = (double)GetSampleRate();

    while( true )
    {
        const U64 edge_sample = mInput->GetSampleNumber();
        const bool new_state_high = mInput->GetBitState();  // state AFTER edge

        const double t_s = (double)edge_sample / sample_rate;

        U64 dt_samples = 0;
        double dt_s = 0.0;

        if( mHaveLastEdge )
        {
            dt_samples = edge_sample - mLastEdgeSample;
            dt_s = (double)dt_samples / sample_rate;
        }

        // Direction labels based on new state after edge:
        // HIGH means 0->1 (rising), LOW means 1->0 (falling)
        const char* transition = new_state_high ? "0->1" : "1->0";
        const char* edge_dir   = new_state_high ? "rising" : "falling";
        const char* level      = new_state_high ? "HIGH" : "LOW";

        // Frame V1 (legacy)
        Frame frame;
        frame.mStartingSampleInclusive = edge_sample;
        frame.mEndingSampleInclusive   = edge_sample;
        frame.mData1 = new_state_high ? 1 : 0;   // 1=rising(0->1), 0=falling(1->0)
        frame.mData2 = mEdgeIndex;               // edge index
        mResults->AddFrame( frame );

        // Frame V2 (table columns)
        FrameV2 v2;
        v2.AddInteger( "edge_index", (S64)mEdgeIndex );
        v2.AddString( "transition", transition ); // "0->1" or "1->0"
        v2.AddString( "edge", edge_dir );         // "rising" or "falling"
        v2.AddString( "level", level );           // "HIGH" or "LOW" (post-edge)
        v2.AddDouble( "t_s", t_s );
        v2.AddDouble( "dt_s", mHaveLastEdge ? dt_s : 0.0 );

        mResults->AddFrameV2( v2, "transition", edge_sample, edge_sample );

        mResults->CommitResults();
        ReportProgress( edge_sample );

        // Update tracking
        mHaveLastEdge = true;
        mLastEdgeSample = edge_sample;
        mEdgeIndex++;

        // If we ran out of currently-available edges, wait for more capture data (live capture case).
        while( !mInput->DoMoreTransitionsExistInCurrentData() )
        {
            // If capture stopped, analyzer thread will be asked to exit; bail out cleanly.
            // (No WaitForMoreData() in this SDK variant.)
            std::this_thread::sleep_for( std::chrono::milliseconds( 10 ) );

            // Keep UI responsive/progress updated during long idle periods.
            ReportProgress( edge_sample );
            mResults->CommitResults();
        }

        mInput->AdvanceToNextEdge();
    }
}

U32 DigitalTransitionsAnalyzer::GenerateSimulationData( U64, U32, SimulationChannelDescriptor** )
{
    return 0;
}

U32 DigitalTransitionsAnalyzer::GetMinimumSampleRateHz()
{
    return 1;
}

const char* DigitalTransitionsAnalyzer::GetAnalyzerName() const
{
    return "Digital Transitions";
}

// Plugin exports (Logic looks for these exact C symbols)
extern "C"
{
ANALYZER_EXPORT const char* GetAnalyzerName()
{
    return "Digital Transitions";
}

ANALYZER_EXPORT const char* GetAnalyzerVersion()
{
    return "0.0.1";
}

ANALYZER_EXPORT Analyzer* CreateAnalyzer()
{
    return new DigitalTransitionsAnalyzer();
}

ANALYZER_EXPORT void DestroyAnalyzer( Analyzer* analyzer )
{
    delete analyzer;
}
}