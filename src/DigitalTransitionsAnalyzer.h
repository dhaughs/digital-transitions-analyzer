#pragma once

#include <Analyzer.h>
#include <memory>

class DigitalTransitionsAnalyzerSettings;
class DigitalTransitionsAnalyzerResults;

class DigitalTransitionsAnalyzer : public Analyzer2
{
public:
    DigitalTransitionsAnalyzer();
    virtual ~DigitalTransitionsAnalyzer();

    virtual void SetupResults() override;
    virtual void WorkerThread() override;
    virtual bool NeedsRerun() override { return false; }
    virtual U32 GenerateSimulationData( U64 minimum_sample_index,
                                        U32 device_sample_rate,
                                        SimulationChannelDescriptor** simulation_channels ) override;

    virtual U32 GetMinimumSampleRateHz() override;
    virtual const char* GetAnalyzerName() const override;

protected:
    std::unique_ptr<DigitalTransitionsAnalyzerSettings> mSettings;
    std::unique_ptr<DigitalTransitionsAnalyzerResults> mResults;

    AnalyzerChannelData* mInput = nullptr;

    bool mHaveLastEdge = false;
    U64  mLastEdgeSample = 0;
    U64  mEdgeIndex = 0;
};