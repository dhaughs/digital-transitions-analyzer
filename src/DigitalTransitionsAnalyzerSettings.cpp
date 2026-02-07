#include "DigitalTransitionsAnalyzerSettings.h"
#include <AnalyzerHelpers.h>

DigitalTransitionsAnalyzerSettings::DigitalTransitionsAnalyzerSettings()
    : mInputChannel( UNDEFINED_CHANNEL )
{
    mInputChannelInterface.reset( new AnalyzerSettingInterfaceChannel() );
    mInputChannelInterface->SetTitleAndTooltip( "Input", "Digital channel to log transitions from" );
    mInputChannelInterface->SetChannel( mInputChannel );
    mInputChannelInterface->SetSelectionOfNoneIsAllowed( false );

    AddInterface( mInputChannelInterface.get() );

    ClearChannels();
    AddChannel( mInputChannel, "Input", true );
}

DigitalTransitionsAnalyzerSettings::~DigitalTransitionsAnalyzerSettings() = default;

bool DigitalTransitionsAnalyzerSettings::SetSettingsFromInterfaces()
{
    mInputChannel = mInputChannelInterface->GetChannel();

    ClearChannels();
    AddChannel( mInputChannel, "Input", true );

    return true;
}

void DigitalTransitionsAnalyzerSettings::UpdateInterfacesFromSettings()
{
    mInputChannelInterface->SetChannel( mInputChannel );
}

void DigitalTransitionsAnalyzerSettings::LoadSettings( const char* settings )
{
    SimpleArchive text_archive;
    text_archive.SetString( settings );

    text_archive >> mInputChannel;

    ClearChannels();
    AddChannel( mInputChannel, "Input", true );

    UpdateInterfacesFromSettings();
}

const char* DigitalTransitionsAnalyzerSettings::SaveSettings()
{
    SimpleArchive text_archive;
    text_archive << mInputChannel;

    return SetReturnString( text_archive.GetString() );
}