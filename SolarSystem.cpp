#include "SolarSystem.h"

SolarSystem::SolarSystem() : showOrbits(true) {}

void SolarSystem::addObject(std::unique_ptr<CelestialBody> body) {
    bodies.push_back(std::move(body));
}

void SolarSystem::update(float dt) {
    for (auto& body : bodies) {
        body->update(dt);
    }
}

void SolarSystem::draw(sf::RenderWindow& window) const {
    for (auto& body : bodies) {
        body->draw(window, showOrbits);
    }
}

void SolarSystem::toggleOrbits() {
    showOrbits = !showOrbits;
}

size_t SolarSystem::getBodyCount() const {
    return bodies.size();
}