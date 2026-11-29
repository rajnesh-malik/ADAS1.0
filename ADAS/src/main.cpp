
#include <iostream>
#include <memory>

#include "sensors/RadarSimulator.h"
#include "applications/FCW.h"

#include "managers/SensorManager.h"
#include "managers/ApplicationManager.h"

#include "services/Logger.h"
#include "services/ConfigManager.h"

using namespace adas;

int main()
{
    Logger::info("Starting ADAS Platform v1.0");

    // 1. Load configuration
    ConfigManager config;

    if (!config.load("config/adas_config.json"))
    {
        Logger::error("ADAS startup failed");
        return 1;
    }

    // 2. Create Sensor Manager
    SensorManager sensorManager;

    auto radar = std::make_shared<RadarSimulator>();

    sensorManager.registerSensor(radar);

    sensorManager.initializeSensors();

    // 3. Create Application Manager
    ApplicationManager applicationManager;

    auto fcw = std::make_shared<FCW>(
        config.getWarningTTC(),
        config.getCriticalTTC()
    );

    applicationManager.registerApplication(fcw);

    applicationManager.initializeApplications();

    Logger::info("ADAS Platform initialization completed");

    // 4. Main simulation loop
    for (int cycle = 0; cycle < 5; ++cycle)
    {
        Logger::info(
            "ADAS Cycle: " + std::to_string(cycle + 1)
        );

        // Acquire sensor measurements
        auto measurements = sensorManager.acquireData();

        // Execute ADAS applications
        for (const auto& data : measurements)
        {
            applicationManager.executeApplications(data);
        }
    }

    Logger::info("ADAS Platform execution completed");

    return 0;
}
