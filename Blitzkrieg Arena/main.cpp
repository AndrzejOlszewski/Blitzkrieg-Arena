#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>

struct Bullet {
    sf::Sprite sprite;
    sf::Vector2f velocity;
    bool isEnemy;
};

struct Enemy {
    sf::Sprite sprite;
    float vx;
    float fireTimer;
};

sf::Vector2f getExactOrigin(const sf::Image& img, sf::IntRect rect) {
    unsigned int minX = rect.position.x + rect.size.x, maxX = rect.position.x;
    unsigned int minY = rect.position.y + rect.size.y, maxY = rect.position.y;
    for (unsigned int y = rect.position.y; y < rect.position.y + rect.size.y; ++y) {
        for (unsigned int x = rect.position.x; x < rect.position.x + rect.size.x; ++x) {
            if (img.getPixel({ x, y }).a > 0) {
                minX = std::min(minX, x); maxX = std::max(maxX, x);
                minY = std::min(minY, y); maxY = std::max(maxY, y);
            }
        }
    }
    return { ((minX + maxX) / 2.f) - rect.position.x + 0.5f,
             ((minY + maxY) / 2.f) - rect.position.y + 0.5f };
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzKriegArena");
    win.setFramerateLimit(60);

    // Player Tank (Rotated 180° to face UP)
    sf::Texture tankTex;
    if (!tankTex.loadFromFile("Assets/KV-2_preview.png")) std::cout << "Error loading KV-2\n";
    sf::Sprite tankSprite(tankTex);
    sf::Vector2f tankSize(tankTex.getSize());
    tankSprite.setOrigin({ tankSize.x / 2.f, tankSize.y / 2.f });
    tankSprite.setPosition({ 540.f, 900.f });
    tankSprite.setRotation(sf::degrees(180.f));

    // Load all 6 enemy tanks (All already face DOWN in their PNG files)
    std::vector<std::string> enemyFiles = {
        "Assets/E-100_preview.png", "Assets/M-6_preview.png",
        "Assets/Pz.Kpfw.IV_preview.png", "Assets/T34_preview.png",
        "Assets/Tiger-II_preview.png", "Assets/VK.3601h_preview.png"
    };
    std::vector<sf::Texture> enemyTexs(enemyFiles.size());
    for (size_t i = 0; i < enemyFiles.size(); ++i) enemyTexs[i].loadFromFile(enemyFiles[i]);

    // Bullet Setup with exact pixel alignment
    sf::Image bulletImg;
    bulletImg.loadFromFile("Assets/M484BulletCollectionTank.png");
    bulletImg.createMaskFromColor(sf::Color::Black);
    sf::Texture bulletTex;
    bulletTex.loadFromImage(bulletImg);

    int cellW = bulletTex.getSize().x / 4;
    int cellH = bulletTex.getSize().y / 4;
    sf::IntRect playerRect({ 3 * cellW, 3 * cellH }, { cellW, cellH });
    sf::IntRect enemyRect({ 0 * cellW, 0 * cellH }, { cellW, cellH });
    sf::Vector2f playerBulletOrigin = getExactOrigin(bulletImg, playerRect);
    sf::Vector2f enemyBulletOrigin = getExactOrigin(bulletImg, enemyRect);

    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    sf::Clock fireCooldown, enemySpawnClock, clock;

    while (win.isOpen()) {
        float dt = clock.restart().asSeconds();
        while (const auto ev = win.pollEvent()) {
            if (ev->is<sf::Event::Closed>()) win.close();
        }

        // 1. Player Movement & Strict Map Clamp
        float speed = 350.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) tankSprite.move({ -speed * dt, 0.f });
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) tankSprite.move({ speed * dt, 0.f });
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) tankSprite.move({ 0.f, -speed * dt });
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) tankSprite.move({ 0.f, speed * dt });

        sf::Vector2f tPos = tankSprite.getPosition();
        float halfW = tankSize.x / 2.f, halfH = tankSize.y / 2.f;
        tPos.x = std::clamp(tPos.x, halfW, 1080.f - halfW);
        tPos.y = std::clamp(tPos.y, halfH, 1080.f - halfH);
        tankSprite.setPosition(tPos);

        // 2. Player Shooting (Exact alignment preserved)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && fireCooldown.getElapsedTime().asSeconds() > 0.25f) {
            fireCooldown.restart();
            sf::Sprite b(bulletTex, playerRect);
            b.setOrigin(playerBulletOrigin);
            b.setScale({ 2.f, 2.f });
            b.setRotation(sf::degrees(-90.f));
            b.setPosition(tPos + sf::Vector2f{ 0.f, -(tankSize.y / 2.f) - 4.f });
            bullets.push_back({ b, { 0.f, -850.f }, false });
        }

        // 3. Spawn Random Enemy Tank (0° rotation = ALL facing DOWN)
        if (enemySpawnClock.getElapsedTime().asSeconds() > 1.4f) {
            enemySpawnClock.restart();
            size_t idx = std::rand() % enemyTexs.size();
            sf::Sprite eSprite(enemyTexs[idx]);
            sf::Vector2f eSize(enemyTexs[idx].getSize());
            eSprite.setOrigin({ eSize.x / 2.f, eSize.y / 2.f });

            float eHalfW = eSize.x / 2.f;
            float spawnX = eHalfW + static_cast<float>(std::rand() % static_cast<int>(1080.f - eSize.x));
            eSprite.setPosition({ spawnX, -eSize.y });

            float sideSpeed = (std::rand() % 2 == 0 ? 1.f : -1.f) * (120.f + std::rand() % 130);
            enemies.push_back({ eSprite, sideSpeed, 0.5f });
        }

        // 4. Update Enemies & Hard-Clamp Left/Right Walls
        for (size_t i = 0; i < enemies.size(); ) {
            enemies[i].sprite.move({ enemies[i].vx * dt, 180.f * dt });

            sf::Vector2f ePos = enemies[i].sprite.getPosition();
            float eHalfW = enemies[i].sprite.getGlobalBounds().size.x / 2.f;
            float eHalfH = enemies[i].sprite.getGlobalBounds().size.y / 2.f;

            if (ePos.x <= eHalfW) {
                ePos.x = eHalfW;
                enemies[i].vx = std::abs(enemies[i].vx);
            }
            else if (ePos.x >= 1080.f - eHalfW) {
                ePos.x = 1080.f - eHalfW;
                enemies[i].vx = -std::abs(enemies[i].vx);
            }
            enemies[i].sprite.setPosition(ePos);

            // Enemy Firing
            enemies[i].fireTimer += dt;
            if (enemies[i].fireTimer >= 1.4f) {
                enemies[i].fireTimer = 0.f;
                sf::Sprite eb(bulletTex, enemyRect);
                eb.setOrigin(enemyBulletOrigin);
                eb.setScale({ 2.f, 2.f });
                eb.setRotation(sf::degrees(90.f));
                eb.setPosition(ePos + sf::Vector2f{ 0.f, eHalfH + 4.f });
                bullets.push_back({ eb, { 0.f, 550.f }, true });
            }

            if (ePos.y > 1080.f + eHalfH) enemies.erase(enemies.begin() + i);
            else ++i;
        }

        // 5. Update Bullets & Collisions
        for (size_t i = 0; i < bullets.size(); ) {
            bullets[i].sprite.move(bullets[i].velocity * dt);
            bool hit = false;

            if (!bullets[i].isEnemy) {
                for (size_t j = 0; j < enemies.size(); ++j) {
                    if (bullets[i].sprite.getGlobalBounds().findIntersection(enemies[j].sprite.getGlobalBounds())) {
                        enemies.erase(enemies.begin() + j);
                        hit = true;
                        break;
                    }
                }
            }
            else if (bullets[i].sprite.getGlobalBounds().findIntersection(tankSprite.getGlobalBounds())) {
                tankSprite.setPosition({ 540.f, 900.f });
                hit = true;
            }

            float by = bullets[i].sprite.getPosition().y;
            if (hit || by < -50.f || by > 1130.f) bullets.erase(bullets.begin() + i);
            else ++i;
        }

        // 6. Draw Everything
        win.clear(sf::Color(45, 50, 40));
        for (const auto& b : bullets) win.draw(b.sprite);
        for (const auto& e : enemies) win.draw(e.sprite);
        win.draw(tankSprite);
        win.display();
    }
    return 0;
}