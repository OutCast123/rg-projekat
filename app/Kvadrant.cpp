#include "Kvadrant.hpp"
#include <glm/gtc/matrix_transform.hpp>

Kvadrant::Kvadrant(glm::vec2 offset, glm::vec3 color)
    : offset(offset)
    , color(color) {}

void Kvadrant::setColor(const glm::vec3 &c) {
    color = c;
}

glm::vec3 Kvadrant::getColor() const {
    return color;
}

glm::vec2 Kvadrant::getOffset() const {
    return offset;
}

glm::mat4 Kvadrant::getModel() const {
    return glm::translate(glm::mat4(1.0f), glm::vec3(offset, 0.0f));
}

void Kvadrant::setTextureFactor(float f) {
    textureFactor = f;
}

float Kvadrant::getTextureFactor() const {
    return textureFactor;
}