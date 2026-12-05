#ifndef SPACE_OBJECTS_H
#define SPACE_OBJECTS_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

class CelestialBody {
protected:
    std::string name;
    float radius;
    sf::Color color;
    sf::Vector2f position;

    static int bodyCount;

public:
    CelestialBody(const std::string& name, float radius, sf::Color color, sf::Vector2f pos = {0.f, 0.f});
    CelestialBody(const CelestialBody& other);
    virtual ~CelestialBody();

    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window, bool showOrbits) const = 0;

    sf::Vector2f getPosition() const { return position; }
    std::string getName() const { return name; }
    static int getBodyCount() { return bodyCount; }

    friend std::ostream& operator<<(std::ostream& os, const CelestialBody& body);
};

class Star : public CelestialBody {
private:
    float glowRadius;
    float pulseTime;

public:
    Star(const std::string& name, float radius, sf::Color color, sf::Vector2f pos);
    Star(const std::string& name, sf::Vector2f pos);

    void update(float dt) override;
    void draw(sf::RenderWindow& window, bool showOrbits) const override;
};

class Planet : public CelestialBody {
protected:
    float semiMajorAxis;
    float semiMinorAxis;
    float angularSpeed;
    float currentAngle;
    sf::Vector2f orbitCenter;
    bool hasRings;

public:
    Planet(const std::string& name, float radius, sf::Color color,
           sf::Vector2f orbitCenter, float a, float b, float speed,
           float startAngle = 0.f, bool hasRings = false);

    Planet(const std::string& name, float radius, sf::Color color,
           sf::Vector2f orbitCenter, float orbitRadius, float speed);

    void update(float dt) override;
    void draw(sf::RenderWindow& window, bool showOrbits) const override;
};

class Moon : public Planet {
private:
    const Planet* parentPlanet;

public:
    Moon(const std::string& name, float radius, sf::Color color,
         const Planet* parent, float orbitRadius, float speed);

    void update(float dt) override;
};

#endif 