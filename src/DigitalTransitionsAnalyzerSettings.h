#pragma once

#include <AnalyzerSettings.h>
#include <memory>

class DigitalTransitionsAnalyzerSettings : public AnalyzerSettings
{
public:
    DigitalTransitionsAnalyzerSettings();
    virtual ~DigitalTransitionsAnalyzerSettings();

    virtual bool SetSettingsFromInterfaces() override;
    void UpdateInterfacesFromSettings();
    virtual void LoadSettings( const char* settings ) override;
    virtual const char* SaveSettings() override;

    Channel mInputChannel;

protected:
    std::unique_ptr<AnalyzerSettingInterfaceChannel> mInputChannelInterface;
};