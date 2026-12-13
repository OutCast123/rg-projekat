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
    float skretanje;
    float nagib;
    float brzina = 3.0f;
    float osetljivost = 0.1f;
    bool naPodu = false;
    float visinaOciju = 0.05f;
    float granicaPoda = 2.9f;

    void azuriraj();
    void ogranici();
public:
    Kamera(glm::vec3 pozicija, float skretanje, float nagib);

    glm::mat4 getView() const;
    glm::vec3 getPozicija() const;
    bool isNaPodu() const;
    void setNaPodu(bool u);
    void pomeri(Smer smer, float dt);
    void rotiraj(float dx, float dy);
};