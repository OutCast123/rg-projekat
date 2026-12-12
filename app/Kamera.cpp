#include "Kamera.hpp"

#include <glm/gtc/matrix_transform.hpp>

Kamera::Kamera(glm::vec3 pozicija, float yaw, float pitch)
    : pozicija(pozicija), worldUp(0.0f, 1.0f, 0.0f), yaw(yaw), pitch(pitch) {
    azuriraj();
}

void Kamera::azuriraj() {
    glm::vec3 smer;
    smer.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    smer.y = sin(glm::radians(pitch));
    smer.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(smer);
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

glm::mat4 Kamera::getView() const {
    return glm::lookAt(pozicija, pozicija + front, up);
}

glm::vec3 Kamera::getPozicija() const {
    return pozicija;
}

void Kamera::pomeri(Smer smer, float dt) {
    float v = brzina * dt;
    if (smer == Smer::Napred) pozicija += front * v;
    if (smer == Smer::Nazad) pozicija -= front * v;
    if (smer == Smer::Levo) pozicija -= right * v;
    if (smer == Smer::Desno) pozicija += right * v;
    if (smer == Smer::Gore) pozicija += worldUp * v;
    if (smer == Smer::Dole) pozicija -= worldUp * v;
}

void Kamera::rotiraj(float dx, float dy) {
    yaw += dx * osetljivost;
    pitch += dy * osetljivost;
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
    azuriraj();
}