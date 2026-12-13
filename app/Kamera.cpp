#include "Kamera.hpp"

#include <glm/gtc/matrix_transform.hpp>

Kamera::Kamera(glm::vec3 pozicija, float skretanje, float nagib)
    : pozicija(pozicija)
    , worldUp(0.0f, 1.0f, 0.0f)
    , skretanje(skretanje)
    , nagib(nagib) {
    azuriraj();
}

void Kamera::azuriraj() {
    glm::vec3 smer;
    smer.x = cos(glm::radians(skretanje)) * cos(glm::radians(nagib));
    smer.y = sin(glm::radians(nagib));
    smer.z = sin(glm::radians(skretanje)) * cos(glm::radians(nagib));
    front = glm::normalize(smer);
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

void Kamera::ogranici() {
    pozicija.y = visinaOciju;
    if (pozicija.x > granicaPoda) pozicija.x = granicaPoda;
    if (pozicija.x < -granicaPoda) pozicija.x = -granicaPoda;
    if (pozicija.z > granicaPoda) pozicija.z = granicaPoda;
    if (pozicija.z < -granicaPoda) pozicija.z = -granicaPoda;
}

bool Kamera::unutarKocke(const glm::vec3 &tacka) const {
    if (kocke == nullptr) return false;
    for (const Kocka &k: *kocke) {
        if (k.unutra(tacka, razmakOdKocke)) return true;
    }
    return false;
}

glm::mat4 Kamera::getView() const {
    return glm::lookAt(pozicija, pozicija + front, up);
}

glm::vec3 Kamera::getPozicija() const {
    return pozicija;
}

bool Kamera::isNaPodu() const {
    return naPodu;
}

void Kamera::setNaPodu(bool u) {
    naPodu = u;
    if (naPodu) ogranici();
}

void Kamera::setKocke(const std::vector<Kocka> *k) {
    kocke = k;
}

void Kamera::pomeri(Smer smer, float dt) {
    float v = brzina * dt;
    glm::vec3 staraPozicija = pozicija;

    glm::vec3 napred = front;
    if (naPodu) napred = glm::normalize(glm::vec3(front.x, 0.0f, front.z));

    if (smer == Smer::Napred) pozicija += napred * v;
    if (smer == Smer::Nazad) pozicija -= napred * v;
    if (smer == Smer::Levo) pozicija -= right * v;
    if (smer == Smer::Desno) pozicija += right * v;
    if (!naPodu && smer == Smer::Gore) pozicija += worldUp * v;
    if (!naPodu && smer == Smer::Dole) pozicija -= worldUp * v;

    if (naPodu) {
        ogranici();
        if (unutarKocke(pozicija) && !unutarKocke(staraPozicija)) {
            pozicija = staraPozicija;
        }
    }
}

void Kamera::rotiraj(float dx, float dy) {
    skretanje += dx * osetljivost;
    nagib += dy * osetljivost;
    if (nagib > 89.0f) nagib = 89.0f;
    if (nagib < -89.0f) nagib = -89.0f;
    azuriraj();
}