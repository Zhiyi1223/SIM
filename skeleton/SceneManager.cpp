#include "SceneManager.h"
#include "P0S_Scene.h"
#include "P1S.h"
#include "P12S.h"
#include "P2S.h"
#include "P3S.h"
#include "P4S.h"
#include "DemoWind.h"
#include <iostream>

// Solicita el cambio de escena. Si el nombre no está registrado, se escribe
// un error en stderr y la solicitud se ignora.
void SceneManager::changeScene(const std::string& name) {
    if (m_factories.find(name) == m_factories.end()) {
        std::cerr << "[SceneManager Error] Escena no registrada: " << name << "\n";
        return;
    }
    m_pendingSceneName = name;
    m_hasPendingChange = true;
}

// Realiza la transición a la escena pendiente: limpia la escena actual,
// crea la nueva usando la fábrica y la inicializa.
void SceneManager::applyPendingSceneChange() {
    if (!m_hasPendingChange) return;

    if (m_currentScene) {
        m_currentScene->cleanup();
    }

    m_currentScene = m_factories[m_pendingSceneName]();
    if (m_currentScene) {
        m_currentScene->init();
        std::cout << "[SceneManager] Escena cargada: " << m_pendingSceneName << "\n";
    }

    m_hasPendingChange = false;
    m_pendingSceneName.clear();
}

// Llamada por frame: aplica el cambio pendiente antes de actualizar la escena
// para evitar modificar la escena mientras está siendo usada.
void SceneManager::update(double dt) {
    if (m_hasPendingChange) {
        applyPendingSceneChange();
    }

    if (m_currentScene) {
        m_currentScene->update(dt);
    }
}

// Reenvía eventos de teclado a la escena actual. Mantener este método simple
// permite centralizar atajos globales si se desea en el futuro.
void SceneManager::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {
    // Teclas globales de navegación entre prácticas
    
    //Actividad 3 P0
    if (key == '0') {
        changeScene("P0S_Scene");
        return;
    }

    if (key == '1') {
        changeScene("P1S");
        return;
    }
    if (key == '2') {
        changeScene("P12S");
        return;
    }
    if (key == '3') {
        changeScene("P2S");
        return;
    }
    if (key == '4') {
        changeScene("P3S");
        return;
    }
    if (key == '5') {
        changeScene("P4S");
        return;
    }
    if (key == 'd') {
        changeScene("DemoWind");
        return;
    }

    if (key == '.') {
        changeScene("EscenaVacia");
        return; // Consumimos el evento para que no interfiera con la escena
    }

    // Si no es una tecla de navegación global, se la pasamos a la escena activa
    if (m_currentScene != nullptr) {
        m_currentScene->keyPress(key, cameraTransform);
    }
}