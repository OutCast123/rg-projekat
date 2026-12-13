#pragma once

#include <glm/glm.hpp>

class Kocka {

private:
    glm::vec2 pozicija;
    float velicina;
    float ugao;

public:
    Kocka(glm::vec2 pozicija, float velicina, float ugao);

    glm::mat4 getModel() const;
    glm::mat4 getInverzniModel() const;
    bool unutra(const glm::vec3 &tacka, float razmak) const;
};