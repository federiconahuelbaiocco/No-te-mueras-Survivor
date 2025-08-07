#pragma once
#include "EntityManager.h"
#include "Personaje.h"
#include "Enemigo.h"
#include "PocionDeVida.h"
#include "GemaDeExperiencia.h"
#include "Boss.h"
#include "SoundManager.h"

class CollisionManager {
private:
    Personaje* personaje;
    EntityManager* entityManager;
    SoundManager* soundManager;

public:
    CollisionManager(Personaje* personaje, EntityManager* entityManager, SoundManager* soundManager)
        : personaje(personaje), entityManager(entityManager), soundManager (soundManager) {}

    void checkCollisions();
    void ColisionesEntreEnemigos(float distanciaMin = 30.f, float fuerza = 25.f);
};
