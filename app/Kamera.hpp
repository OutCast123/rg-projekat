#pragma once

#include <glm/glm.hpp>

enum class Smer { Napred, Nazad, Levo, Desno, Gore, Dole };

class Kamera {

private:
    glm::vec3 pozicija;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 worldUp;
    float yaw;
    float pitch;
    float brzina = 3.0f;
    float osetljivost = 0.1f;

    void azuriraj();
public:
    Kamera(glm::vec3 pozicija, float yaw, float pitch);

    glm::mat4 getView() const;
    glm::vec3 getPozicija() const;
    void pomeri(Smer smer, float dt);
    void rotiraj(float dx, float dy);
};