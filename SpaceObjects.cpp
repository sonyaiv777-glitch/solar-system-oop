#include "SpaceObjects.h"
#include <cmath>

int CelestialBody::bodyCount = 0;

CelestialBody::CelestialBody(const std::string& name, float radius, sf::Color color, sf::Vector2f pos)
    : name(name), radius(radius), color(color), position(pos) {
    bodyCount++;
}

CelestialBody::CelestialBody(const CelestialBody& other)
    : name(other.name), radius(other.radius), color(other.color), position(other.position) {
    bodyCount++;
}

CelestialBody::~CelestialBody() {
    bodyCount--;
}

std::ostream& operator<<(std::ostream& os, const CelestialBody& body) {
    os << "Объект: " << body.name << " | Радиус: " << body.radius
       << " | Позиция: (" << body.position.x << ", " << body.position.y << ")";
    return os;
}


Star::Star(const std::string& name, float radius, sf::Color color, sf::Vector2f pos)
    : CelestialBody(name, radius, color, pos), glowRadius(radius * 1.35f), pulseTime(0.f) {}

Star::Star(const std::string& name, sf::Vector2f pos)
    : CelestialBody(name, 35.f, sf::Color(255, 210, 50), pos), glowRadius(48.f), pulseTime(0.f) {}

void Star::update(float dt) {
    pulseTime += dt * 2.5f;
}

void Star::draw(sf::RenderWindow& window, bool showOrbits) const {
    (void)showOrbits;

    float currentGlow = glowRadius + std::sin(pulseTime) * 3.f;
    sf::CircleShape glow(currentGlow);
    glow.setOrigin(currentGlow, currentGlow);
    glow.setPosition(position);
    glow.setFillColor(sf::Color(color.r, color.g, color.b, 60));
    window.draw(glow);

    sf::CircleShape shape(radius);
    shape.setOrigin(radius, radius);
    shape.setPosition(position);
    shape.setFillColor(color);
    window.draw(shape);
}