#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

struct Bullet {
    sf::Sprite sprite;
    sf::Vector2f velocity;
};

int main() {
    sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzKriegArena");
    win.setFramerateLimit(60);

    // 1. Load Tank Texture
    sf::Texture tankTex;
    if (!tankTex.loadFromFile("Assets/KV-2_preview.png")) {
        std::cout << "Sorry error didnt load the tank" << std::endl;
    }

    sf::Sprite tankSprite(tankTex);
    sf::Vector2f tankSize(tankTex.getSize());
    tankSprite.setOrigin({ tankSize.x / 2.f, tankSize.y / 2.f });
    tankSprite.setPosition({ 540.f, 900.f });
    tankSprite.setRotation(sf::degrees(180.f)); // Faces UP

    // 2. Load Bullet Image & Remove Black Background
    sf::Image bulletImg;
    if (!bulletImg.loadFromFile("Assets/M484BulletCollectionTank.png")) {
        std::cout << "Sorry error didnt load the bullets" << std::endl;
    }
    bulletImg.createMaskFromColor(sf::Color::Black);

    sf::Texture bulletTex;
    if (!bulletTex.loadFromImage(bulletImg)) {
        std::cout << "Failed to create texture from masked image" << std::endl;
    }

    // 3. Find Exact Pixel Center of the Chosen Bullet Sprite
    int cellWidth = bulletTex.getSize().x / 4;
    int cellHeight = bulletTex.getSize().y / 4;

    int col = 3; // Largest size
    int row = 2; // Yellow color
    sf::IntRect cellRect({ col * cellWidth, row * cellHeight }, { cellWidth, cellHeight });

    unsigned int minX = cellRect.position.x + cellRect.size.x;
    unsigned int maxX = cellRect.position.x;
    unsigned int minY = cellRect.position.y + cellRect.size.y;
    unsigned int maxY = cellRect.position.y;

    for (unsigned int y = cellRect.position.y; y < cellRect.position.y + cellRect.size.y; ++y) {
        for (unsigned int x = cellRect.position.x; x < cellRect.position.x + cellRect.size.x; ++x) {
            if (bulletImg.getPixel({ x, y }).a > 0) {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }
        }
    }

    sf::Vector2f exactBulletOrigin(
        ((minX + maxX) / 2.f) - cellRect.position.x + 0.5f,
        ((minY + maxY) / 2.f) - cellRect.position.y + 0.5f
    );

    std::vector<Bullet> bullets;
    sf::Clock fireCooldown;

    sf::Clock clock;
    float speed = 350.f;
    float bulletSpeed = 850.f;

    while (win.isOpen()) {
        float dt = clock.restart().asSeconds();
        while (const auto ev = win.pollEvent()) {
            if (ev->is<sf::Event::Closed>()) {
                win.close();
            }
        }

        // --- CLASSIC 4-WAY WASD MOVEMENT ---
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) tankSprite.move({ -speed * dt, 0.f });
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) tankSprite.move({ speed * dt, 0.f });
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) tankSprite.move({ 0.f, -speed * dt });
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) tankSprite.move({ 0.f, speed * dt });

        // Keep tank inside the screen borders
        sf::Vector2f tPos = tankSprite.getPosition();
        float halfW = tankSize.x / 2.f;
        float halfH = tankSize.y / 2.f;
        if (tPos.x < halfW) tPos.x = halfW;
        if (tPos.x > 1080.f - halfW) tPos.x = 1080.f - halfW;
        if (tPos.y < halfH) tPos.y = halfH;
        if (tPos.y > 1080.f - halfH) tPos.y = 1080.f - halfH;
        tankSprite.setPosition(tPos);

        // --- FIRE BULLET FROM EXACT BARREL TIP (Spacebar) ---
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && fireCooldown.getElapsedTime().asSeconds() > 0.25f) {
            fireCooldown.restart();

            sf::Sprite newBulletSprite(bulletTex);
            newBulletSprite.setTextureRect(cellRect);
            newBulletSprite.setOrigin(exactBulletOrigin);
            newBulletSprite.setScale({ 2.f, 2.f });
            newBulletSprite.setRotation(sf::degrees(-90.f)); // Points straight UP

            // Spawn right at the tip of the barrel
            float muzzleOffsetX = 0.f; // Tweak by +1.f or -1.f if the tank PNG itself is slightly asymmetric
            float muzzleOffsetY = -(tankSize.y / 2.f) - 4.f;
            newBulletSprite.setPosition(tankSprite.getPosition() + sf::Vector2f{ muzzleOffsetX, muzzleOffsetY });

            bullets.push_back({ newBulletSprite, { 0.f, -bulletSpeed } });
        }

        // --- UPDATE & CLEAN UP BULLETS ---
        for (size_t i = 0; i < bullets.size(); ) {
            bullets[i].sprite.move(bullets[i].velocity * dt);

            if (bullets[i].sprite.getPosition().y < -50.f) {
                bullets.erase(bullets.begin() + i);
            }
            else {
                ++i;
            }
        }

        // --- DRAW ---
        win.clear(sf::Color(45, 50, 40));
        for (const auto& b : bullets) {
            win.draw(b.sprite);
        }
        win.draw(tankSprite);
        win.display();
    }

    return 0;
}