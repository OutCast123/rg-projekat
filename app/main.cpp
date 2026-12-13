#include <glad/glad.h>
#include <GLFW/glfw3.h>


#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

#include "Kamera.hpp"
#include "Kocka.hpp"
#include "Kvadrant.hpp"
#include "Shader.hpp"
#include "Teksture.hpp"
#include <glm/gtc/matrix_transform.hpp>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window);
void mouse_callback(GLFWwindow *window, double xpos, double ypos);
void crtaj(const Shader &shader, const std::vector<Texture> &teksture);
void crtajOse(const Shader &shader);
void crtajRavan(const Shader &shader);
void crtajPod(const Shader &shader, const std::vector<Texture> &teksture);
void crtajKocke(const Shader &shader, const std::vector<Texture> &teksture);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

bool g_linear = true;
bool g_promeniFilter = false;

Kamera g_kamera(glm::vec3(2.0f, 2.0f, 3.0f), -123.7f, -29.0f);
float g_deltaTime = 0.0f;
double g_poslednjiX = 0.0;
double g_poslednjiY = 0.0;
bool g_prviMis = true;

std::vector<Kvadrant> g_kvadranti = {
        Kvadrant({0.5f, 0.5f}, {1.0f, 1.0f, 1.0f}),
        Kvadrant({-0.5f, 0.5f}, {1.0f, 1.0f, 1.0f}),
        Kvadrant({-0.5f, -0.5f}, {1.0f, 1.0f, 1.0f}),
        Kvadrant({0.5f, -0.5f}, {1.0f, 1.0f, 1.0f}),
};

std::vector<Kocka> g_kocke = {
        Kocka({-2.0f, -1.5f}, 0.8f, 20.0f),
        Kocka({2.0f, -1.5f}, 1.2f, 45.0f),
        Kocka({-1.8f, 1.5f}, 1.0f, -30.0f),
        Kocka({1.8f, 1.5f}, 0.6f, 60.0f),
};

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Strahinja Vasiljevic", nullptr, nullptr);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    g_kamera.setKocke(&g_kocke);
    if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }
    glEnable(GL_DEPTH_TEST);

    {
        Shader shader("./app/shaders/vertex.vs", "./app/shaders/fragment.fs");
        if (!shader.isValid()) {
            glfwTerminate();
            return -1;
        }

        std::vector<Texture> teksture;
        teksture.reserve(4);
        teksture.emplace_back("resources/teksture/tekstura1.jpg");
        teksture.emplace_back("resources/teksture/tekstura2.jpg");
        teksture.emplace_back("resources/teksture/tekstura3.jpg");
        teksture.emplace_back("resources/teksture/tekstura4.jpg");

        shader.use();
        shader.setInt("tekstura", 0);

        float vertices[] = {
                -0.5f,
                -0.5f,
                0.0f,
                0.0f,
                0.0f,
                0.5f,
                -0.5f,
                0.0f,
                1.0f,
                0.0f,
                -0.5f,
                0.5f,
                0.0f,
                0.0f,
                1.0f,
                0.5f,
                0.5f,
                0.0f,
                1.0f,
                1.0f,
        };

        unsigned indices[] = {
                0, 1, 3, 0, 2, 3};

        unsigned int VBO, VAO, EBO;

        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);

        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) 0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) (3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        float ose[] = {
                -10.0f,
                0.0f,
                0.0f,
                10.0f,
                0.0f,
                0.0f,
                0.0f,
                -10.0f,
                0.0f,
                0.0f,
                10.0f,
                0.0f,
                0.0f,
                0.0f,
                -10.0f,
                0.0f,
                0.0f,
                10.0f,
        };

        unsigned int VBOose, VAOose;

        glGenVertexArrays(1, &VAOose);
        glBindVertexArray(VAOose);

        glGenBuffers(1, &VBOose);
        glBindBuffer(GL_ARRAY_BUFFER, VBOose);
        glBufferData(GL_ARRAY_BUFFER, sizeof(ose), ose, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *) 0);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        float ravan[] = {
                -2.0f,
                -2.0f,
                0.0f,
                2.0f,
                -2.0f,
                0.0f,
                2.0f,
                2.0f,
                0.0f,
                -2.0f,
                -2.0f,
                0.0f,
                2.0f,
                2.0f,
                0.0f,
                -2.0f,
                2.0f,
                0.0f,
        };

        unsigned int VBOravan, VAOravan;

        glGenVertexArrays(1, &VAOravan);
        glBindVertexArray(VAOravan);

        glGenBuffers(1, &VBOravan);
        glBindBuffer(GL_ARRAY_BUFFER, VBOravan);
        glBufferData(GL_ARRAY_BUFFER, sizeof(ravan), ravan, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *) 0);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        float kocka[] = {
                -0.5f,
                -0.5f,
                0.5f,
                0.0f,
                0.0f,
                0.5f,
                -0.5f,
                0.5f,
                1.0f,
                0.0f,
                0.5f,
                0.5f,
                0.5f,
                1.0f,
                1.0f,
                -0.5f,
                0.5f,
                0.5f,
                0.0f,
                1.0f,

                0.5f,
                -0.5f,
                -0.5f,
                0.0f,
                0.0f,
                -0.5f,
                -0.5f,
                -0.5f,
                1.0f,
                0.0f,
                -0.5f,
                0.5f,
                -0.5f,
                1.0f,
                1.0f,
                0.5f,
                0.5f,
                -0.5f,
                0.0f,
                1.0f,

                -0.5f,
                -0.5f,
                -0.5f,
                0.0f,
                0.0f,
                -0.5f,
                -0.5f,
                0.5f,
                1.0f,
                0.0f,
                -0.5f,
                0.5f,
                0.5f,
                1.0f,
                1.0f,
                -0.5f,
                0.5f,
                -0.5f,
                0.0f,
                1.0f,

                0.5f,
                -0.5f,
                0.5f,
                0.0f,
                0.0f,
                0.5f,
                -0.5f,
                -0.5f,
                1.0f,
                0.0f,
                0.5f,
                0.5f,
                -0.5f,
                1.0f,
                1.0f,
                0.5f,
                0.5f,
                0.5f,
                0.0f,
                1.0f,

                -0.5f,
                0.5f,
                0.5f,
                0.0f,
                0.0f,
                0.5f,
                0.5f,
                0.5f,
                1.0f,
                0.0f,
                0.5f,
                0.5f,
                -0.5f,
                1.0f,
                1.0f,
                -0.5f,
                0.5f,
                -0.5f,
                0.0f,
                1.0f,

                -0.5f,
                -0.5f,
                -0.5f,
                0.0f,
                0.0f,
                0.5f,
                -0.5f,
                -0.5f,
                1.0f,
                0.0f,
                0.5f,
                -0.5f,
                0.5f,
                1.0f,
                1.0f,
                -0.5f,
                -0.5f,
                0.5f,
                0.0f,
                1.0f,
        };

        unsigned indicesKocke[] = {
                0, 1, 2, 2, 3, 0,
                4, 5, 6, 6, 7, 4,
                8, 9, 10, 10, 11, 8,
                12, 13, 14, 14, 15, 12,
                16, 17, 18, 18, 19, 16,
                20, 21, 22, 22, 23, 20};

        unsigned int VBOkocka, VAOkocka, EBOkocka;

        glGenVertexArrays(1, &VAOkocka);
        glBindVertexArray(VAOkocka);

        glGenBuffers(1, &VBOkocka);
        glBindBuffer(GL_ARRAY_BUFFER, VBOkocka);
        glBufferData(GL_ARRAY_BUFFER, sizeof(kocka), kocka, GL_STATIC_DRAW);

        glGenBuffers(1, &EBOkocka);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBOkocka);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indicesKocke), indicesKocke, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) 0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) (3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            static double poslednjiFrejm = 0.0;
            double trenutniFrejm = glfwGetTime();
            g_deltaTime = (float) (trenutniFrejm - poslednjiFrejm);
            poslednjiFrejm = trenutniFrejm;
            processInput(window);

            if (g_promeniFilter) {
                g_promeniFilter = false;
                GLint f = g_linear ? GL_LINEAR : GL_NEAREST;
                for (auto &t: teksture) t.setFilter(f);
            }

            static double poslednjaProvera = 0.0;
            double sad = glfwGetTime();
            if (sad - poslednjaProvera > 0.5) {
                poslednjaProvera = sad;
                if (shader.reloadIfChanged()) {
                    shader.use();
                    shader.setInt("tekstura", 0);
                }
            }

            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.use();
            shader.setMat4("view", g_kamera.getView());
            shader.setMat4("projection", glm::perspective(glm::radians(45.0f), (float) SCR_WIDTH / (float) SCR_HEIGHT, 0.01f, 100.0f));

            glBindVertexArray(VAO);
            crtajPod(shader, teksture);
            crtaj(shader, teksture);

            glBindVertexArray(VAOkocka);
            crtajKocke(shader, teksture);

            glBindVertexArray(VAOravan);
            crtajRavan(shader);

            glBindVertexArray(VAOose);
            crtajOse(shader);

            glfwSwapBuffers(window);
        }

        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
        glDeleteVertexArrays(1, &VAOose);
        glDeleteBuffers(1, &VBOose);
        glDeleteVertexArrays(1, &VAOravan);
        glDeleteBuffers(1, &VBOravan);
        glDeleteVertexArrays(1, &VAOkocka);
        glDeleteBuffers(1, &VBOkocka);
        glDeleteBuffers(1, &EBOkocka);
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) g_kamera.pomeri(Smer::Napred, g_deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) g_kamera.pomeri(Smer::Nazad, g_deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) g_kamera.pomeri(Smer::Levo, g_deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) g_kamera.pomeri(Smer::Desno, g_deltaTime);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) g_kamera.pomeri(Smer::Gore, g_deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) g_kamera.pomeri(Smer::Dole, g_deltaTime);

    bool shift = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
                 glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;

    static bool tWasPressed = false;
    bool tPressed = glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS;
    bool tJustPressed = tPressed && !tWasPressed;
    tWasPressed = tPressed;

    static bool cWasPressed = false;
    bool cPressed = glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS;
    if (cPressed && !cWasPressed) {
        g_kamera.setNaPodu(!g_kamera.isNaPodu());
    }
    cWasPressed = cPressed;

    static bool fWasPressed = false;
    bool fPressed = glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS;
    if (fPressed && !fWasPressed) {
        g_linear = !g_linear;
        g_promeniFilter = true;
        std::cout << "Filter: " << (g_linear ? "GL_LINEAR" : "GL_NEAREST") << "\n";
    }
    fWasPressed = fPressed;

    if (!shift) return;

    static int selected = -1;

    for (int k = 0; k < 4; k++) {
        if (glfwGetKey(window, GLFW_KEY_1 + k) == GLFW_PRESS) {
            selected = k;
        }
    }

    if (selected < 0) return;

    if (tJustPressed) {
        float f = g_kvadranti[selected].getTextureFactor();
        g_kvadranti[selected].setTextureFactor(f == 1.0f ? 0.65f : 1.0f);
    }

    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        g_kvadranti[selected].setColor({1.0f, 0.0f, 0.0f});
        g_kvadranti[selected].setTextureFactor(0.0f);
    } else if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS) {
        g_kvadranti[selected].setColor({0.0f, 1.0f, 0.0f});
        g_kvadranti[selected].setTextureFactor(0.0f);
    } else if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
        g_kvadranti[selected].setColor({0.0f, 0.0f, 1.0f});
        g_kvadranti[selected].setTextureFactor(0.0f);
    }
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}

void crtaj(const Shader &shader, const std::vector<Texture> &teksture) {
    shader.setMat4("model", g_kvadranti[0].getModel());
    shader.setVec4("ourColor", g_kvadranti[0].getColor(), 1.0f);
    shader.setFloat("useTexture", g_kvadranti[0].getTextureFactor());
    teksture[0].bind(0);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    shader.setMat4("model", g_kvadranti[1].getModel());
    shader.setVec4("ourColor", g_kvadranti[1].getColor(), 1.0f);
    shader.setFloat("useTexture", g_kvadranti[1].getTextureFactor());
    teksture[1].bind(0);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    shader.setMat4("model", g_kvadranti[2].getModel());
    shader.setVec4("ourColor", g_kvadranti[2].getColor(), 1.0f);
    shader.setFloat("useTexture", g_kvadranti[2].getTextureFactor());
    teksture[2].bind(0);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    shader.setMat4("model", g_kvadranti[3].getModel());
    shader.setVec4("ourColor", g_kvadranti[3].getColor(), 1.0f);
    shader.setFloat("useTexture", g_kvadranti[3].getTextureFactor());
    teksture[3].bind(0);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void crtajOse(const Shader &shader) {
    glDisable(GL_DEPTH_TEST);
    glLineWidth(10.0f);
    shader.setMat4("model", glm::mat4(1.0f));
    shader.setFloat("useTexture", 0.0f);

    shader.setVec4("ourColor", 1.0f, 0.0f, 0.0f, 1.0f);
    glDrawArrays(GL_LINES, 0, 2);

    shader.setVec4("ourColor", 0.0f, 1.0f, 0.0f, 1.0f);
    glDrawArrays(GL_LINES, 2, 2);

    shader.setVec4("ourColor", 0.0f, 0.0f, 1.0f, 1.0f);
    glDrawArrays(GL_LINES, 4, 2);
    glEnable(GL_DEPTH_TEST);
}

void crtajRavan(const Shader &shader) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    shader.setMat4("model", glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.001f)));
    shader.setFloat("useTexture", 0.0f);
    shader.setVec4("ourColor", 0.6f, 0.6f, 0.6f, 0.4f);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void crtajPod(const Shader &shader, const std::vector<Texture> &teksture) {
    glm::mat4 model = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::scale(model, glm::vec3(6.0f, 6.0f, 1.0f));

    shader.setMat4("model", model);
    shader.setVec4("ourColor", 1.0f, 1.0f, 1.0f, 1.0f);
    shader.setFloat("useTexture", 1.0f);
    teksture[0].bind(0);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void crtajKocke(const Shader &shader, const std::vector<Texture> &teksture) {
    for (int i = 0; i < 4; i++) {
        shader.setMat4("model", g_kocke[i].getModel());
        shader.setVec4("ourColor", 1.0f, 1.0f, 1.0f, 1.0f);
        shader.setFloat("useTexture", 1.0f);
        teksture[i].bind(0);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }
}

void mouse_callback(GLFWwindow *window, double xpos, double ypos) {
    if (g_prviMis) {
        g_poslednjiX = xpos;
        g_poslednjiY = ypos;
        g_prviMis = false;
    }

    float dx = (float) (xpos - g_poslednjiX);
    float dy = (float) (g_poslednjiY - ypos);
    g_poslednjiX = xpos;
    g_poslednjiY = ypos;

    g_kamera.rotiraj(dx, dy);
}