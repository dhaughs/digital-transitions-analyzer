#ifndef DIGITALTRANSITIONS_SIMULATION_DATA_GENERATOR
#define DIGITALTRANSITIONS_SIMULATION_DATA_GENERATOR

#include <SimulationChannelDescriptor.h>
#include <string>
class DigitalTransitionsAnalyzerSettings;

class DigitalTransitionsSimulationDataGenerator
{
public:
	DigitalTransitionsSimulationDataGenerator();
	~DigitalTransitionsSimulationDataGenerator();

	void Initialize( U32 simulation_sample_rate, DigitalTransitionsAnalyzerSettings* settings );
	U32 GenerateSimulationData( U64 newest_sample_requested, U32 sample_rate, SimulationChannelDescriptor** simulation_channel );

protected:
	DigitalTransitionsAnalyzerSettings* mSettings;
	U32 mSimulationSampleRateHz;

protected:
	void CreateSerialByte();
	std::string mSerialText;
	U32 mStringIndex;

	SimulationChannelDescriptor mSerialSimulationData;

};
#endif //DIGITALTRANSITIONS_SIMULATION_DATA_GENERATOR