#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <random>
#include <map>

// Forward declarations
class Entity;
class Player;
class Enemy;
class Level;

// Color schemes for different zones
enum class ZoneType {
    NORMAL,    // Green/Cyan
    CORRUPTED, // Red
    FROZEN,    // Blue
    ADMIN      // Purple
};

// Entity types
enum class EntityType {
    PLAYER,
    ENEMY_BASIC,
    ENEMY_FAST,
    ENEMY_TANK,
    ITEM,
    WALL
};

// Position struct
struct Position {
    int x, y;
    Position(int x = 0, int y = 0) : x(x), y(y) {}
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

// Base Entity class
class Entity {
protected:
    Position pos;
    char symbol;
    sf::Color color;
    int health;
    int maxHealth;
    bool alive;

public:
    Entity(Position p, char sym, sf::Color col, int hp);
    virtual ~Entity() = default;
    
    virtual void update(float dt) {}
    virtual char getSymbol() const { return symbol; }
    virtual sf::Color getColor() const { return color; }
    Position getPosition() const { return pos; }
    void setPosition(Position p) { pos = p; }
    bool isAlive() const { return alive; }
    int getHealth() const { return health; }
    void takeDamage(int amount);
    virtual void onDeath() {}
};

// Player class
class Player : public Entity {
private:
    int score;
    int dataFragments;
    float hackCooldown;
    float attackCooldown;

public:
    Player(Position p);
    void update(float dt) override;
    void move(int dx, int dy, Level& level);
    bool canHack() const { return hackCooldown <= 0; }
    void hack();
    void attack();
    int getScore() const { return score; }
    void addScore(int points) { score += points; }
    void addFragment() { dataFragments++; }
    int getFragments() const { return dataFragments; }
};

// Enemy class
class Enemy : public Entity {
private:
    EntityType type;
    float moveTimer;
    float moveDelay;
    bool hacked;

public:
    Enemy(Position p, EntityType t);
    void update(float dt) override;
    void moveTowards(Position target, Level& level);
    bool isHacked() const { return hacked; }
    void setHacked(bool h) { hacked = h; }
    EntityType getType() const { return type; }
};

// Level/Dungeon generator
class Level {
private:
    int width, height;
    std::vector<std::vector<char>> tiles;
    ZoneType zoneType;
    std::vector<std::shared_ptr<Enemy>> enemies;
    std::vector<Position> items;
    int level;

public:
    Level(int w, int h, int lvl);
    void generate();
    char getTile(int x, int y) const;
    bool isWalkable(int x, int y) const;
    void setTile(int x, int y, char tile);
    
    sf::Color getTileColor(int x, int y) const;
    ZoneType getZoneType() const { return zoneType; }
    
    std::vector<std::shared_ptr<Enemy>>& getEnemies() { return enemies; }
    std::vector<Position>& getItems() { return items; }
    
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getLevel() const { return level; }
};

// Main Game class
class Game {
private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Shader crtShader;
    sf::Shader glowShader;
    
    std::unique_ptr<Player> player;
    std::unique_ptr<Level> currentLevel;
    
    int cellSize;
    float time;
    bool gameOver;
    bool glitchEffect;
    float glitchTimer;
    
    sf::RenderTexture gameTexture;
    
    // Random
    std::mt19937 rng;

public:
    Game();
    ~Game() = default;
    
    void run();
    
private:
    void processEvents();
    void update(float dt);
    void render();
    void renderASCII();
    void renderUI();
    void applyShaders();
    
    void nextLevel();
    void triggerGlitch();
    void gameOverScreen();
    
    bool loadShaders();
};

#endif // GAME_H
