#ifndef SOLAR_SYSTEM_H
#define SOLAR_SYSTEM_H

#include "SpaceObjects.h"
#include <vector>
#include <memory>

class SolarSystem {
private:
    std::vector<std::unique_ptr<CelestialBody>> bodies;
    bool showOrbits;

public:
    SolarSystem();
    ~SolarSystem() = default;

    void addObject(std::unique_ptr<CelestialBody> body);
    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    void toggleOrbits();

    size_t getBodyCount() const;
};

#endif