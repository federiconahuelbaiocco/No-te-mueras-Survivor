#include "Entity.h"

Entity::Entity(sf::Texture& texture)
    : texture(texture), alive(true)
{
    sprite.setTexture(texture);
}

Entity::Entity(sf::Texture& texture, const sf::Vector2f& posicion, float velocidad, float escala)
    : texture(texture), sprite(texture), speed(velocidad), alive(true)
{
    sprite.setPosition(posicion);
    sprite.setScale(escala, escala);
}

Entity::~Entity() = default;

void Entity::update(float deltaTime, sf::View& view) {

}

void Entity::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}

bool Entity::isAlive() const {
    return alive;
}

void Entity::kill() {
    alive = false;
}

sf::Vector2f Entity::getPosition() const {
    return sprite.getPosition();
}

void Entity::setPosition(const sf::Vector2f& pos) {
    sprite.setPosition(pos);
}

sf::FloatRect Entity::getBounds() const {
    return sprite.getGlobalBounds();
}
sf::FloatRect Entity::getHitbox() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    float offsetX = bounds.width * 0.1f;
    float offsetY = bounds.height * 0.20f;
    float width = bounds.width * 0.6f;
    float height = bounds.height * 0.6f;
    return {bounds.left + offsetX, bounds.top + offsetY, width, height};
}

void Entity::setSpritePosition(const sf::Vector2f& pos) {
    sprite.setPosition(pos);
}

void Entity::setSpriteScale(float x, float y) {
    sprite.setScale(x, y);
}

void Entity::setSpriteTextureRect(const sf::IntRect& rect) {
    sprite.setTextureRect(rect);
}

void Entity::setSpriteOrigin(float x, float y) {
    sprite.setOrigin(x, y);
}

void Entity::setSpeed(float nuevaVelocidad) {
    speed = nuevaVelocidad;
}

float Entity::getSpeed() const {
    return speed;
}

void Entity::setFrameSize(int width, int height) {
    frameWidth = width;
    frameHeight = height;
}

int Entity::getFrameWidth() const {
    return frameWidth;
}

int Entity::getFrameHeight() const {
    return frameHeight;
}

sf::Vector2f Entity::getSpriteScale() const {
    return sprite.getScale();
}

void Entity::setTotalFrames(int cantidad) {
    totalFrames = cantidad;
}

int Entity::getTotalFrames() const {
    return totalFrames;
}

void Entity::setCurrentFrame(int frame) {
    currentFrame = frame;
}

int Entity::getCurrentFrame() const {
    return currentFrame;
}

void Entity::setFrameTime(sf::Time tiempo) {
    frameTime = tiempo;
}

sf::Time Entity::getFrameTime() const {
    return frameTime;
}

sf::Clock& Entity::getClock() {
    return clock;
}

void Entity::move(const sf::Vector2f& offset) {
    sprite.move(offset);
}

void Entity::setSpriteTexture(const sf::Texture& nuevaTextura) {
    sprite.setTexture(nuevaTextura);
}
