#include "CollisionManager.h"
#include "SoundManager.h"
#include <iostream>
#include <cmath>

void CollisionManager::checkCollisions() {
    auto& entities = entityManager->getEntities();

    for (auto* entidad : entities) {
        if (!entidad->isAlive()) continue;

        // — PROYECTIL contra ENEMIGOS —
        if (auto* proyectil = dynamic_cast<Proyectil*>(entidad)) {
            for (auto* otra : entities) {
                if (!otra->isAlive() || otra == proyectil) continue;

                if (auto* enemigo = dynamic_cast<Enemigo*>(otra)) {
                    if (proyectil->getBounds().intersects(enemigo->getHitbox())) {
                        enemigo->recibirDanio(personaje->getDanio());
                        proyectil->kill();
                        break;
                    }
                }
                else if (auto* boss = dynamic_cast<Boss*>(otra)) {
                    if (proyectil->getBounds().intersects(boss->getHitbox())) {
                        enemigo->recibirDanio(personaje->getDanio());
                        proyectil->kill();
                        break;
                    }
                }
            }
        }

        // — PERSONAJE contra ENTIDADES —
        else if (entidad->getHitbox().intersects(personaje->getHitbox())) {
            if (auto* pocion = dynamic_cast<PocionDeVida*>(entidad)) {
                entidad->kill();
                personaje->curar(50);
                personaje->agregarScore(10);
                soundManager->playPocionDeVidaSoundEffect();
            }
            else if (auto* gema = dynamic_cast<GemaDeExperiencia*>(entidad)) {
                entidad->kill();
                personaje->ganarXP(15);
                personaje->agregarScore(125);
                soundManager->playGemaDeExperienciaSoundEffect();
            }
            else if (auto* enemigo = dynamic_cast<Enemigo*>(entidad)) {
                if (enemigo->clockAtaque.getElapsedTime().asSeconds() >= enemigo->intervaloAtaque) {
                    personaje->recibirDanio(10);
                    enemigo->clockAtaque.restart();
                    soundManager->playContactoDanioSoundEffect();
                }
            }
            else if (auto* boss = dynamic_cast<Boss*>(entidad)) {
                if (boss->clockAtaque.getElapsedTime().asSeconds() >= boss->intervaloAtaque) {
                    personaje->recibirDanio(50);
                    boss->clockAtaque.restart();
                    soundManager->playContactoDanioSoundEffect();
                }
            }
        }
    }
}
void CollisionManager::ColisionesEntreEnemigos(float distanciaMin, float fuerza)
{
    const auto& entidades = entityManager->getEntities();

    for (size_t i = 0; i < entidades.size(); ++i) {
        Enemigo* e1 = dynamic_cast<Enemigo*>(entidades[i]);
        if (!e1 || !e1->isAlive()) continue;

        for (size_t j = i + 1; j < entidades.size(); ++j) {
            Enemigo* e2 = dynamic_cast<Enemigo*>(entidades[j]);
            if (!e2 || !e2->isAlive()) continue;

            sf::Vector2f pos1 = e1->getPosition();
            sf::Vector2f pos2 = e2->getPosition();
            float dx = pos2.x - pos1.x;
            float dy = pos2.y - pos1.y;
            float dist = std::sqrt(dx * dx + dy * dy);

            if (dist < distanciaMin && dist > 0.f) {
                sf::Vector2f direccion = (pos2 - pos1) / dist;
                float intensidad = (distanciaMin - dist) / distanciaMin;

                e1->mover(-direccion * intensidad * fuerza * 0.5f);
                e2->mover(direccion * intensidad * fuerza * 0.5f);
            }
        }
    }
}
