#pragma once
#include <SFML/Graphics.hpp>

class Entity : public sf::Drawable, public sf::Transformable
{
protected:
    sf::Sprite sprite;
    sf::Texture& texture;
    sf::Clock clock;
    sf::Time frameTime = sf::seconds(0.1f);

    bool alive;
    float speed = 5.0f;
    int frameWidth = 0;
    int frameHeight = 0;
    int currentFrame = 0;
    int totalFrames = 1;


public:
    Entity(sf::Texture& texture);
    Entity(sf::Texture& texture, const sf::Vector2f& posicion, float velocidad, float escala);
    virtual ~Entity();

    virtual void update(float deltaTime, sf::View& view) = 0;
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    virtual bool isAlive() const;
    virtual void kill();
    sf::Sprite& getSprite() { return sprite; }
    const sf::Sprite& getSprite() const { return sprite; }

    void setSpritePosition(const sf::Vector2f& pos);
    void setSpriteScale(float x, float y);
    void setSpriteTextureRect(const sf::IntRect& rect);
    void setSpriteOrigin(float x, float y);
    void setSpeed(float nuevaVelocidad);
    void setFrameSize(int width, int height);
    void move(const sf::Vector2f& offset);
    void setSpriteTexture(const sf::Texture& nuevaTextura);

    sf::Vector2f getSpriteScale() const;
    int getFrameWidth() const;
    int getFrameHeight() const;
    float getSpeed() const;

    void setTotalFrames(int cantidad);
    int getTotalFrames() const;

    void setCurrentFrame(int frame);
    int getCurrentFrame() const;

    void setFrameTime(sf::Time tiempo);
    sf::Time getFrameTime() const;

    sf::Clock& getClock();


    sf::Vector2f getPosition() const;
    void setPosition(const sf::Vector2f& pos);
    sf::FloatRect getBounds() const;
    virtual sf::FloatRect getHitbox() const;

    virtual void recibirDanio(int cantidad) {}
};
