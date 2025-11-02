#include "../include/game.h"
#include <iostream>
#include <cmath>
#include <algorithm>

// Entity Implementation
Entity::Entity(Position p, char sym, sf::Color col, int hp)
    : pos(p), symbol(sym), color(col), health(hp), maxHealth(hp), alive(true) {}

void Entity::takeDamage(int amount) {
    health -= amount;
    if (health <= 0) {
        health = 0;
        alive = false;
        onDeath();
    }
}

// Player Implementation
Player::Player(Position p)
    : Entity(p, '@', sf::Color::Cyan, 100),
      score(0), dataFragments(0), hackCooldown(0), attackCooldown(0) {}

void Player::update(float dt) {
    if (hackCooldown > 0) hackCooldown -= dt;
    if (attackCooldown > 0) attackCooldown -= dt;
}

void Player::move(int dx, int dy, Level& level) {
    Position newPos(pos.x + dx, pos.y + dy);
    if (level.isWalkable(newPos.x, newPos.y)) {
        pos = newPos;
    }
}

void Player::hack() {
    hackCooldown = 3.0f;
}

void Player::attack() {
    attackCooldown = 0.5f;
}

// Enemy Implementation
Enemy::Enemy(Position p, EntityType t)
    : Entity(p, 'E', sf::Color::Red, 50),
      type(t), moveTimer(0), moveDelay(1.0f), hacked(false) {
    
    switch(type) {
        case EntityType::ENEMY_BASIC:
            symbol = 'E';
            color = sf::Color::Red;
            health = maxHealth = 30;
            moveDelay = 1.0f;
            break;
        case EntityType::ENEMY_FAST:
            symbol = 'F';
            color = sf::Color(255, 100, 100);
            health = maxHealth = 20;
            moveDelay = 0.5f;
            break;
        case EntityType::ENEMY_TANK:
            symbol = 'T';
            color = sf::Color(200, 0, 0);
            health = maxHealth = 100;
            moveDelay = 2.0f;
            break;
        default:
            break;
    }
    
    if (hacked) {
        color = sf::Color::Green;
    }
}

void Enemy::update(float dt) {
    moveTimer += dt;
}

void Enemy::moveTowards(Position target, Level& level) {
    if (moveTimer < moveDelay) return;
    moveTimer = 0;
    
    // Simple pathfinding
    int dx = (target.x > pos.x) ? 1 : (target.x < pos.x) ? -1 : 0;
    int dy = (target.y > pos.y) ? 1 : (target.y < pos.y) ? -1 : 0;
    
    // Try to move
    Position newPos(pos.x + dx, pos.y + dy);
    if (level.isWalkable(newPos.x, newPos.y)) {
        pos = newPos;
    } else if (dx != 0 && level.isWalkable(pos.x + dx, pos.y)) {
        pos.x += dx;
    } else if (dy != 0 && level.isWalkable(pos.x, pos.y + dy)) {
        pos.y += dy;
    }
}

// Level Implementation
Level::Level(int w, int h, int lvl)
    : width(w), height(h), level(lvl) {
    tiles.resize(height, std::vector<char>(width, '.'));
    
    // Determine zone type based on level
    if (lvl % 5 == 0) zoneType = ZoneType::ADMIN;
    else if (lvl % 3 == 0) zoneType = ZoneType::FROZEN;
    else if (lvl % 2 == 0) zoneType = ZoneType::CORRUPTED;
    else zoneType = ZoneType::NORMAL;
}

void Level::generate() {
    // Fill with floor
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            tiles[y][x] = '.';
        }
    }
    
    // Add walls around border
    for (int x = 0; x < width; x++) {
        tiles[0][x] = '#';
        tiles[height-1][x] = '#';
    }
    for (int y = 0; y < height; y++) {
        tiles[y][0] = '#';
        tiles[y][width-1] = '#';
    }
    
    // Generate random rooms and corridors
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> roomCount(3, 6);
    
    int numRooms = roomCount(gen);
    for (int i = 0; i < numRooms; i++) {
        std::uniform_int_distribution<> roomW(5, 10);
        std::uniform_int_distribution<> roomH(5, 8);
        std::uniform_int_distribution<> roomX(2, width - 12);
        std::uniform_int_distribution<> roomY(2, height - 10);
        
        int w = roomW(gen);
        int h = roomH(gen);
        int x = roomX(gen);
        int y = roomY(gen);
        
        // Draw room
        for (int ry = y; ry < y + h && ry < height - 1; ry++) {
            for (int rx = x; rx < x + w && rx < width - 1; rx++) {
                if (rx == x || rx == x + w - 1 || ry == y || ry == y + h - 1) {
                    tiles[ry][rx] = '#';
                } else {
                    tiles[ry][rx] = '.';
                }
            }
        }
    }
    
    // Spawn enemies
    std::uniform_int_distribution<> enemyCount(3 + level, 8 + level);
    int numEnemies = enemyCount(gen);
    
    for (int i = 0; i < numEnemies; i++) {
        Position enemyPos;
        do {
            std::uniform_int_distribution<> posX(2, width - 3);
            std::uniform_int_distribution<> posY(2, height - 3);
            enemyPos = Position(posX(gen), posY(gen));
        } while (!isWalkable(enemyPos.x, enemyPos.y));
        
        std::uniform_int_distribution<> enemyType(0, 2);
        EntityType type;
        switch(enemyType(gen)) {
            case 0: type = EntityType::ENEMY_BASIC; break;
            case 1: type = EntityType::ENEMY_FAST; break;
            case 2: type = EntityType::ENEMY_TANK; break;
            default: type = EntityType::ENEMY_BASIC;
        }
        
        enemies.push_back(std::make_shared<Enemy>(enemyPos, type));
    }
    
    // Spawn items
    std::uniform_int_distribution<> itemCount(2, 5);
    int numItems = itemCount(gen);
    for (int i = 0; i < numItems; i++) {
        Position itemPos;
        do {
            std::uniform_int_distribution<> posX(2, width - 3);
            std::uniform_int_distribution<> posY(2, height - 3);
            itemPos = Position(posX(gen), posY(gen));
        } while (!isWalkable(itemPos.x, itemPos.y));
        
        items.push_back(itemPos);
    }
}

char Level::getTile(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return '#';
    return tiles[y][x];
}

bool Level::isWalkable(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return false;
    return tiles[y][x] == '.';
}

void Level::setTile(int x, int y, char tile) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        tiles[y][x] = tile;
    }
}

sf::Color Level::getTileColor(int x, int y) const {
    char tile = getTile(x, y);
    
    sf::Color baseColor;
    switch(zoneType) {
        case ZoneType::NORMAL:
            baseColor = (tile == '#') ? sf::Color(0, 200, 100) : sf::Color(0, 100, 50);
            break;
        case ZoneType::CORRUPTED:
            baseColor = (tile == '#') ? sf::Color(200, 0, 0) : sf::Color(100, 0, 0);
            break;
        case ZoneType::FROZEN:
            baseColor = (tile == '#') ? sf::Color(0, 150, 255) : sf::Color(0, 50, 150);
            break;
        case ZoneType::ADMIN:
            baseColor = (tile == '#') ? sf::Color(200, 0, 200) : sf::Color(100, 0, 100);
            break;
    }
    
    return baseColor;
}

// Game Implementation
Game::Game()
    : window(sf::VideoMode(1280, 720), "NetRunner - ASCII Cyberpunk Roguelike"),
      cellSize(12), time(0), gameOver(false), glitchEffect(false), glitchTimer(0) {
    
    window.setFramerateLimit(60);
    
    // Load font
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf")) {
        std::cerr << "Failed to load font" << std::endl;
    }
    
    // Create render texture for post-processing
    gameTexture.create(1280, 720);
    
    // Load shaders
    loadShaders();
    
    // Create player and first level
    player = std::make_unique<Player>(Position(5, 5));
    currentLevel = std::make_unique<Level>(100, 50, 1);
    currentLevel->generate();
    
    // Random number generator
    rng.seed(std::random_device()());
}

bool Game::loadShaders() {
    // CRT Shader (we'll create this)
    if (!crtShader.loadFromFile("assets/shaders/crt.frag", sf::Shader::Fragment)) {
        std::cerr << "CRT shader not loaded, continuing without it" << std::endl;
    }
    
    return true;
}

void Game::run() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        time += dt;
        
        processEvents();
        
        if (!gameOver) {
            update(dt);
        }
        
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        
        if (event.type == sf::Event::KeyPressed && !gameOver) {
            switch(event.key.code) {
                case sf::Keyboard::W:
                case sf::Keyboard::Up:
                    player->move(0, -1, *currentLevel);
                    break;
                case sf::Keyboard::S:
                case sf::Keyboard::Down:
                    player->move(0, 1, *currentLevel);
                    break;
                case sf::Keyboard::A:
                case sf::Keyboard::Left:
                    player->move(-1, 0, *currentLevel);
                    break;
                case sf::Keyboard::D:
                case sf::Keyboard::Right:
                    player->move(1, 0, *currentLevel);
                    break;
                case sf::Keyboard::Space:
                    player->attack();
                    break;
                case sf::Keyboard::H:
                    if (player->canHack()) {
                        player->hack();
                    }
                    break;
                case sf::Keyboard::N:
                    nextLevel();
                    break;
                case sf::Keyboard::Escape:
                    window.close();
                    break;
                default:
                    break;
            }
        }
    }
}

void Game::update(float dt) {
    if (glitchTimer > 0) {
        glitchTimer -= dt;
        if (glitchTimer <= 0) {
            glitchEffect = false;
        }
    }
    
    player->update(dt);
    
    // Update and move enemies
    for (auto& enemy : currentLevel->getEnemies()) {
        if (!enemy->isAlive()) continue;
        
        enemy->update(dt);
        
        if (!enemy->isHacked()) {
            enemy->moveTowards(player->getPosition(), *currentLevel);
        }
        
        // Check collision with player
        if (enemy->getPosition() == player->getPosition()) {
            player->takeDamage(10);
            triggerGlitch();
            
            if (!player->isAlive()) {
                gameOver = true;
            }
        }
    }
    
    // Check item collection
    auto& items = currentLevel->getItems();
    for (auto it = items.begin(); it != items.end();) {
        if (*it == player->getPosition()) {
            player->addFragment();
            player->addScore(100);
            it = items.erase(it);
        } else {
            ++it;
        }
    }
    
    // Check if level is cleared
    bool allEnemiesDead = true;
    for (const auto& enemy : currentLevel->getEnemies()) {
        if (enemy->isAlive()) {
            allEnemiesDead = false;
            break;
        }
    }
    
    if (allEnemiesDead && currentLevel->getEnemies().size() > 0) {
        // Level cleared! (could auto-advance or wait for player)
    }
}

void Game::render() {
    // Clear
    gameTexture.clear(sf::Color::Black);
    window.clear(sf::Color::Black);
    
    // Render ASCII art
    renderASCII();
    
    // Render UI
    renderUI();
    
    gameTexture.display();
    
    // Apply shaders if available
    sf::Sprite gameSprite(gameTexture.getTexture());
    
    if (crtShader.isAvailable()) {
        crtShader.setUniform("texture", sf::Shader::CurrentTexture);
        crtShader.setUniform("time", time);
        crtShader.setUniform("glitch", glitchEffect);
        window.draw(gameSprite, &crtShader);
    } else {
        window.draw(gameSprite);
    }
    
    window.display();
}

void Game::renderASCII() {
    Position playerPos = player->getPosition();
    int viewWidth = 80;
    int viewHeight = 40;
    
    int startX = std::max(0, playerPos.x - viewWidth / 2);
    int startY = std::max(0, playerPos.y - viewHeight / 2);
    
    // Render level tiles
    for (int y = 0; y < viewHeight; y++) {
        for (int x = 0; x < viewWidth; x++) {
            int worldX = startX + x;
            int worldY = startY + y;
            
            char tile = currentLevel->getTile(worldX, worldY);
            sf::Color tileColor = currentLevel->getTileColor(worldX, worldY);
            
            sf::Text text;
            text.setFont(font);
            text.setString(tile);
            text.setCharacterSize(cellSize);
            text.setFillColor(tileColor);
            text.setPosition(x * cellSize, y * cellSize);
            
            // Add glow effect (simulate by drawing multiple times with transparency)
            sf::Text glow = text;
            glow.setFillColor(sf::Color(tileColor.r, tileColor.g, tileColor.b, 50));
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) continue;
                    glow.setPosition(x * cellSize + i, y * cellSize + j);
                    gameTexture.draw(glow);
                }
            }
            
            gameTexture.draw(text);
        }
    }
    
    // Render items
    for (const auto& itemPos : currentLevel->getItems()) {
        int screenX = itemPos.x - startX;
        int screenY = itemPos.y - startY;
        
        if (screenX >= 0 && screenX < viewWidth && screenY >= 0 && screenY < viewHeight) {
            sf::Text text;
            text.setFont(font);
            text.setString("$");
            text.setCharacterSize(cellSize);
            text.setFillColor(sf::Color::Yellow);
            text.setPosition(screenX * cellSize, screenY * cellSize);
            gameTexture.draw(text);
        }
    }
    
    // Render enemies
    for (const auto& enemy : currentLevel->getEnemies()) {
        if (!enemy->isAlive()) continue;
        
        Position enemyPos = enemy->getPosition();
        int screenX = enemyPos.x - startX;
        int screenY = enemyPos.y - startY;
        
        if (screenX >= 0 && screenX < viewWidth && screenY >= 0 && screenY < viewHeight) {
            sf::Text text;
            text.setFont(font);
            text.setString(enemy->getSymbol());
            text.setCharacterSize(cellSize);
            text.setFillColor(enemy->getColor());
            text.setPosition(screenX * cellSize, screenY * cellSize);
            
            // Glow effect for enemies
            sf::Text glow = text;
            sf::Color glowColor = enemy->getColor();
            glow.setFillColor(sf::Color(glowColor.r, glowColor.g, glowColor.b, 80));
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) continue;
                    glow.setPosition(screenX * cellSize + i, screenY * cellSize + j);
                    gameTexture.draw(glow);
                }
            }
            
            gameTexture.draw(text);
        }
    }
    
    // Render player
    int playerScreenX = playerPos.x - startX;
    int playerScreenY = playerPos.y - startY;
    
    sf::Text playerText;
    playerText.setFont(font);
    playerText.setString(player->getSymbol());
    playerText.setCharacterSize(cellSize);
    playerText.setFillColor(player->getColor());
    playerText.setPosition(playerScreenX * cellSize, playerScreenY * cellSize);
    
    // Player glow (stronger)
    sf::Text playerGlow = playerText;
    playerGlow.setFillColor(sf::Color(0, 255, 255, 100));
    for (int i = -2; i <= 2; i++) {
        for (int j = -2; j <= 2; j++) {
            if (i == 0 && j == 0) continue;
            playerGlow.setPosition(playerScreenX * cellSize + i, playerScreenY * cellSize + j);
            gameTexture.draw(playerGlow);
        }
    }
    
    gameTexture.draw(playerText);
}

void Game::renderUI() {
    int uiY = 500;
    
    sf::Text healthText;
    healthText.setFont(font);
    healthText.setString("HP: " + std::to_string(player->getHealth()));
    healthText.setCharacterSize(16);
    healthText.setFillColor(sf::Color::Green);
    healthText.setPosition(10, uiY);
    gameTexture.draw(healthText);
    
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setString("SCORE: " + std::to_string(player->getScore()));
    scoreText.setCharacterSize(16);
    scoreText.setFillColor(sf::Color::Cyan);
    scoreText.setPosition(10, uiY + 25);
    gameTexture.draw(scoreText);
    
    sf::Text fragmentsText;
    fragmentsText.setFont(font);
    fragmentsText.setString("DATA: " + std::to_string(player->getFragments()));
    fragmentsText.setCharacterSize(16);
    fragmentsText.setFillColor(sf::Color::Yellow);
    fragmentsText.setPosition(10, uiY + 50);
    gameTexture.draw(fragmentsText);
    
    sf::Text levelText;
    levelText.setFont(font);
    levelText.setString("LEVEL: " + std::to_string(currentLevel->getLevel()));
    levelText.setCharacterSize(16);
    levelText.setFillColor(sf::Color::Magenta);
    levelText.setPosition(10, uiY + 75);
    gameTexture.draw(levelText);
    
    // Controls
    sf::Text controlsText;
    controlsText.setFont(font);
    controlsText.setString("WASD:Move SPACE:Attack H:Hack N:NextLevel ESC:Quit");
    controlsText.setCharacterSize(12);
    controlsText.setFillColor(sf::Color(100, 100, 100));
    controlsText.setPosition(10, 680);
    gameTexture.draw(controlsText);
    
    if (gameOver) {
        sf::Text gameOverText;
        gameOverText.setFont(font);
        gameOverText.setString("SYSTEM COMPROMISED");
        gameOverText.setCharacterSize(48);
        gameOverText.setFillColor(sf::Color::Red);
        gameOverText.setPosition(300, 300);
        gameTexture.draw(gameOverText);
        
        sf::Text finalScore;
        finalScore.setFont(font);
        finalScore.setString("FINAL SCORE: " + std::to_string(player->getScore()));
        finalScore.setCharacterSize(24);
        finalScore.setFillColor(sf::Color::White);
        finalScore.setPosition(450, 360);
        gameTexture.draw(finalScore);
    }
}

void Game::nextLevel() {
    int newLevel = currentLevel->getLevel() + 1;
    currentLevel = std::make_unique<Level>(100, 50, newLevel);
    currentLevel->generate();
    player->setPosition(Position(5, 5));
    player->addScore(500);
}

void Game::triggerGlitch() {
    glitchEffect = true;
    glitchTimer = 0.2f;
}

void Game::gameOverScreen() {
    // Already handled in renderUI()
}
