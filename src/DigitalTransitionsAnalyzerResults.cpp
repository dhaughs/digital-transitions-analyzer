#include "DigitalTransitionsAnalyzerResults.h"
#include "DigitalTransitionsAnalyzer.h"
#include "DigitalTransitionsAnalyzerSettings.h"

#include <AnalyzerHelpers.h>
#include <sstream>
#include <fstream>
#include <iomanip>

DigitalTransitionsAnalyzerResults::DigitalTransitionsAnalyzerResults( DigitalTransitionsAnalyzer* analyzer,
                                                                      DigitalTransitionsAnalyzerSettings* settings )
    : AnalyzerResults(), mSettings( settings ), mAnalyzer( analyzer )
{
}

DigitalTransitionsAnalyzerResults::~DigitalTransitionsAnalyzerResults() = default;

void DigitalTransitionsAnalyzerResults::GenerateBubbleText( U64 /*frame_index*/, Channel& /*channel*/, DisplayBase /*display_base*/ )
{
    // You said you don't care about bubbles — keep them empty.
    ClearResultStrings();
}

static std::string FormatSeconds( double s )
{
    std::ostringstream oss;
    oss.setf( std::ios::fixed );
    oss << std::setprecision( 9 ) << s; // nanosecond-ish precision
    return oss.str();
}

void DigitalTransitionsAnalyzerResults::GenerateFrameTabularText( U64 frame_index, DisplayBase /*display_base*/ )
{
    ClearTabularText();

    // FrameV1 info
    Frame frame = GetFrame( frame_index );

    // We used mData1 = 1 for rising (0->1), 0 for falling (1->0)
    const bool rising = ( frame.mData1 != 0 );
    const char* transition = rising ? "0->1" : "1->0";

    // Sample positions
    const U64 sample = frame.mStartingSampleInclusive;

    // Convert to seconds
    const double sample_rate = (double)mAnalyzer->GetSampleRate();
    const double t_s = ( sample_rate > 0.0 ) ? ( (double)sample / sample_rate ) : 0.0;

    // We don't store dt in the FrameV1 right now; Logic shows Duration column separately.
    // But you *do* want dt in the table. Easiest: compute dt from previous frame's sample.
    double dt_s = 0.0;
    if( frame_index > 0 )
    {
        Frame prev = GetFrame( frame_index - 1 );
        const U64 prev_sample = prev.mStartingSampleInclusive;
        if( sample_rate > 0.0 && sample >= prev_sample )
            dt_s = (double)( sample - prev_sample ) / sample_rate;
    }

    // Edge index in mData2
    const U64 edge_index = frame.mData2;

    // Build a single “data” string (this is what shows up in your screenshot)
    std::ostringstream oss;
    oss << transition
        << "  idx=" << edge_index
        << "  t=" << FormatSeconds( t_s ) << " s"
        << "  dt=" << FormatSeconds( dt_s ) << " s";

    AddTabularText( oss.str().c_str() );
}

void DigitalTransitionsAnalyzerResults::GeneratePacketTabularText( U64 /*packet_id*/, DisplayBase /*display_base*/ )
{
}

void DigitalTransitionsAnalyzerResults::GenerateTransactionTabularText( U64 /*transaction_id*/, DisplayBase /*display_base*/ )
{
}

void DigitalTransitionsAnalyzerResults::GenerateExportFile( const char* file, DisplayBase /*display_base*/, U32 /*export_type_user_id*/ )
{
    // Minimal CSV export of transitions.
    std::ofstream out( file );
    out << "edge_index,transition,sample\n";

    const U64 count = GetNumFrames();
    for( U64 i = 0; i < count; i++ )
    {
        Frame f = GetFrame( i );
        const bool rising = ( f.mData1 != 0 );
        const char* transition = rising ? "0->1" : "1->0";
        out << f.mData2 << "," << transition << "," << f.mStartingSampleInclusive << "\n";
    }
}