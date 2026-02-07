#pragma once

#include <AnalyzerResults.h>

class DigitalTransitionsAnalyzer;
class DigitalTransitionsAnalyzerSettings;

class DigitalTransitionsAnalyzerResults : public AnalyzerResults
{
public:
    DigitalTransitionsAnalyzerResults( DigitalTransitionsAnalyzer* analyzer,
                                       DigitalTransitionsAnalyzerSettings* settings );
    virtual ~DigitalTransitionsAnalyzerResults();

    virtual void GenerateBubbleText( U64 frame_index, Channel& channel, DisplayBase display_base ) override;
    virtual void GenerateFrameTabularText( U64 frame_index, DisplayBase display_base ) override;
    virtual void GeneratePacketTabularText( U64 packet_id, DisplayBase display_base ) override;
    virtual void GenerateTransactionTabularText( U64 transaction_id, DisplayBase display_base ) override;

    virtual void GenerateExportFile( const char* file, DisplayBase display_base, U32 export_type_user_id ) override;

protected:
    DigitalTransitionsAnalyzerSettings* mSettings;
    DigitalTransitionsAnalyzer* mAnalyzer;
};