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

Planet::Planet(const std::string& name, float radius, sf::Color color,
               sf::Vector2f orbitCenter, float a, float b, float speed,
               float startAngle, bool hasRings)
    : CelestialBody(name, radius, color, orbitCenter),
      semiMajorAxis(a), semiMinorAxis(b), angularSpeed(speed),
      currentAngle(startAngle), orbitCenter(orbitCenter), hasRings(hasRings) {
    position.x = orbitCenter.x + semiMajorAxis * std::cos(currentAngle);
    position.y = orbitCenter.y + semiMinorAxis * std::sin(currentAngle);
}

Planet::Planet(const std::string& name, float radius, sf::Color color,
               sf::Vector2f orbitCenter, float orbitRadius, float speed)
    : Planet(name, radius, color, orbitCenter, orbitRadius, orbitRadius, speed, 0.f, false) {}

void Planet::update(float dt) {
    currentAngle += angularSpeed * dt;
    if (currentAngle > 6.2831853f) {
        currentAngle -= 6.2831853f;
    }
    position.x = orbitCenter.x + semiMajorAxis * std::cos(currentAngle);
    position.y = orbitCenter.y + semiMinorAxis * std::sin(currentAngle);
}

void Planet::draw(sf::RenderWindow& window, bool showOrbits) const {
    if (showOrbits) {
        const int points = 100;
        sf::VertexArray orbit(sf::LineStrip, points + 1);
        for (int i = 0; i <= points; ++i) {
            float angle = (static_cast<float>(i) / points) * 6.2831853f;
            float x = orbitCenter.x + semiMajorAxis * std::cos(angle);
            float y = orbitCenter.y + semiMinorAxis * std::sin(angle);
            orbit[i].position = sf::Vector2f(x, y);
            orbit[i].color = sf::Color(100, 100, 120, 110);
        }
        window.draw(orbit);
    }

    if (hasRings) {
        sf::CircleShape ring(radius * 1.7f);
        ring.setOrigin(radius * 1.7f, radius * 1.7f);
        ring.setPosition(position);
        ring.setScale(1.f, 0.45f);
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(2.5f);
        ring.setOutlineColor(sf::Color(210, 190, 140, 180));
        window.draw(ring);
    }

    sf::CircleShape shape(radius);
    shape.setOrigin(radius, radius);
    shape.setPosition(position);
    shape.setFillColor(color);
    window.draw(shape);
}

Moon::Moon(const std::string& name, float radius, sf::Color color,
           const Planet* parent, float orbitRadius, float speed)
    : Planet(name, radius, color, parent->getPosition(), orbitRadius, orbitRadius * 0.85f, speed),
      parentPlanet(parent) {}

void Moon::update(float dt) {
    if (parentPlanet != nullptr) {
        orbitCenter = parentPlanet->getPosition();
    }
    Planet::update(dt);
}