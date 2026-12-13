#include "Kocka.hpp"

#include <glm/gtc/matrix_transform.hpp>

Kocka::Kocka(glm::vec2 pozicija, float velicina, float ugao)
    : pozicija(pozicija)
    , velicina(velicina)
    , ugao(ugao) {}

glm::mat4 Kocka::getModel() const {
    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(pozicija.x, velicina / 2.0f + 0.001f, pozicija.y));
    model = glm::rotate(model, glm::radians(ugao), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(velicina));
    return model;
}

glm::mat4 Kocka::getInverzniModel() const {
    return glm::inverse(getModel());
}

bool Kocka::unutra(const glm::vec3 &tacka, float razmak) const {
    glm::vec3 lokalno = glm::vec3(getInverzniModel() * glm::vec4(tacka, 1.0f));
    float granica = 0.5f + razmak / velicina;
    return glm::abs(lokalno.x) < granica && glm::abs(lokalno.y) < granica && glm::abs(lokalno.z) < granica;
}