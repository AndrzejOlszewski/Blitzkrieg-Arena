#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <string>
#include <cctype>
#include <cstdint>

struct Bullet {
    sf::Sprite sprite;
    sf::Vector2f velocity;
    bool isEnemy;
};

struct Enemy {
    sf::Sprite sprite;
    float vx;
    float fireTimer;
    int hp;
    int maxHp;
};

enum class GameState { MENU, PLAYING, GAMEOVER };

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

void drawPixelText(sf::RenderWindow& win, const std::string& text, sf::Vector2f pos, float scale, sf::Color color) {
    static const struct Glyph { char c; uint8_t rows[7]; } glyphs[] = {
        {'A',{14,17,17,31,17,17,17}}, {'B',{30,17,17,30,17,17,30}}, {'C',{14,17,16,16,16,17,14}},
        {'D',{30,17,17,17,17,17,30}}, {'E',{31,16,16,30,16,16,31}}, {'F',{31,16,16,30,16,16,16}},
        {'G',{14,17,16,23,17,17,15}}, {'H',{17,17,17,31,17,17,17}}, {'I',{14,4,4,4,4,4,14}},
        {'K',{17,18,20,24,20,18,17}}, {'L',{16,16,16,16,16,16,31}}, {'M',{17,27,21,21,17,17,17}},
        {'N',{17,25,21,19,17,17,17}}, {'O',{14,17,17,17,17,17,14}}, {'P',{30,17,17,30,16,16,16}},
        {'R',{30,17,17,30,20,18,17}}, {'S',{15,16,16,14,1,1,30}},   {'T',{31,4,4,4,4,4,4}},
        {'U',{17,17,17,17,17,17,14}}, {'V',{17,17,17,17,17,10,4}},  {'W',{17,17,17,21,21,27,17}},
        {'Y',{17,17,10,4,4,4,4}},     {'Z',{31,1,2,4,8,16,31}},     {'0',{14,17,19,21,25,17,14}},
        {'1',{4,12,4,4,4,4,14}},      {'2',{14,17,1,2,4,8,31}},     {'3',{30,1,1,14,1,1,30}},
        {'4',{2,6,10,18,31,2,2}},     {'5',{31,16,30,1,1,17,14}},   {'6',{14,16,16,30,17,17,14}},
        {'7',{31,1,2,4,8,8,8}},       {'8',{14,17,17,14,17,17,14}}, {'9',{14,17,17,15,1,1,14}},
        {':',{0,4,4,0,4,4,0}},        {' ',{0,0,0,0,0,0,0}}
    };

    sf::RectangleShape px({ scale, scale });
    px.setFillColor(color);
    float cursorX = pos.x;

    for (char raw : text) {
        char ch = (char)std::toupper((unsigned char)raw);
        for (const auto& g : glyphs) {
            if (g.c == ch) {
                for (int r = 0; r < 7; ++r) {
                    for (int c = 0; c < 5; ++c) {
                        if (g.rows[r] & (1 << (4 - c))) {
                            px.setPosition({ cursorX + c * scale, pos.y + r * scale });
                            win.draw(px);
                        }
                    }
                }
                break;
            }
        }
        cursorX += 6.f * scale;
    }
}

int main() {
    std::srand((unsigned)std::time(nullptr));
    sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzKriegArena");
    win.setFramerateLimit(60);

    sf::Texture tankTex;
    if (!tankTex.loadFromFile("Assets/KV-2_preview.png")) std::cout << "Error loading KV-2\n";
    sf::Sprite tankSprite(tankTex);
    sf::Vector2f tankSize(tankTex.getSize());
    tankSprite.setOrigin({ tankSize.x / 2.f, tankSize.y / 2.f });
    tankSprite.setPosition({ 540.f, 900.f });
    tankSprite.setRotation(sf::degrees(180.f));

    std::vector<std::string> enemyFiles = {
        "Assets/E-100_preview.png", "Assets/M-6_preview.png",
        "Assets/Pz.Kpfw.IV_preview.png", "Assets/T34_preview.png",
        "Assets/Tiger-II_preview.png", "Assets/VK.3601h_preview.png"
    };
    std::vector<sf::Texture> enemyTexs(enemyFiles.size());
    for (size_t i = 0; i < enemyFiles.size(); ++i) {
        if (!enemyTexs[i].loadFromFile(enemyFiles[i])) std::cout << "Error loading enemy\n";
    }

    sf::Image bulletImg;
    if (!bulletImg.loadFromFile("Assets/M484BulletCollectionTank.png")) std::cout << "Error loading bullets\n";
    bulletImg.createMaskFromColor(sf::Color::Black);
    sf::Texture bulletTex;
    if (!bulletTex.loadFromImage(bulletImg)) std::cout << "Error creating bullet texture\n";

    int cellW = bulletTex.getSize().x / 4;
    int cellH = bulletTex.getSize().y / 4;
    sf::IntRect playerRect({ 3 * cellW, 3 * cellH }, { cellW, cellH });
    sf::IntRect enemyRect({ 0 * cellW, 0 * cellH }, { cellW, cellH });
    sf::Vector2f playerBulletOrigin = getExactOrigin(bulletImg, playerRect);
    sf::Vector2f enemyBulletOrigin = getExactOrigin(bulletImg, enemyRect);

    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    sf::Clock fireCooldown, enemySpawnClock, clock;

    GameState state = GameState::MENU;
    int score = 0;
    int playerHp = 100;
    const int playerMaxHp = 100;

    sf::RectangleShape playBtn({ 320.f, 80.f });
    playBtn.setPosition({ 380.f, 520.f });
    playBtn.setFillColor(sf::Color(70, 120, 70));
    playBtn.setOutlineThickness(4.f);
    playBtn.setOutlineColor(sf::Color::White);

    sf::RectangleShape hpBack, hpFill;

    auto resetGame = [&]() {
        score = 0;
        playerHp = playerMaxHp;
        enemies.clear();
        bullets.clear();
        tankSprite.setPosition({ 540.f, 900.f });
        fireCooldown.restart();
        enemySpawnClock.restart();
        state = GameState::PLAYING;
        };

    while (win.isOpen()) {
        float dt = clock.restart().asSeconds();
        while (const auto ev = win.pollEvent()) {
            if (ev->is<sf::Event::Closed>()) win.close();

            if (state != GameState::PLAYING) {
                if (const auto* key = ev->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Enter) resetGame();
                }
                if (const auto* mouse = ev->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        sf::Vector2f mPos((float)mouse->position.x, (float)mouse->position.y);
                        if (playBtn.getGlobalBounds().contains(mPos)) resetGame();
                    }
                }
            }
        }

        if (state == GameState::PLAYING) {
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

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && fireCooldown.getElapsedTime().asSeconds() > 0.25f) {
                fireCooldown.restart();
                sf::Sprite b(bulletTex, playerRect);
                b.setOrigin(playerBulletOrigin);
                b.setScale({ 2.f, 2.f });
                b.setRotation(sf::degrees(-90.f));
                b.setPosition(tPos + sf::Vector2f{ 0.f, -(tankSize.y / 2.f) - 4.f });
                bullets.push_back({ b, { 0.f, -850.f }, false });
            }

            if (enemySpawnClock.getElapsedTime().asSeconds() > 1.4f) {
                enemySpawnClock.restart();
                size_t idx = std::rand() % enemyTexs.size();
                sf::Sprite eSprite(enemyTexs[idx]);
                sf::Vector2f eSize(enemyTexs[idx].getSize());
                eSprite.setOrigin({ eSize.x / 2.f, eSize.y / 2.f });

                float eHalfW = eSize.x / 2.f;
                float spawnX = eHalfW + (float)(std::rand() % (int)(1080.f - eSize.x));
                eSprite.setPosition({ spawnX, -eSize.y });

                float sideSpeed = (std::rand() % 2 == 0 ? 1.f : -1.f) * (120.f + std::rand() % 130);
                enemies.push_back({ eSprite, sideSpeed, 0.5f, 3, 3 });
            }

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

            for (size_t i = 0; i < bullets.size(); ) {
            
                    bullets[i].sprite.move(bullets[i].velocity * dt);
                bool hit = false;
                if (!bullets[i].isEnemy) {
                    for (size_t j = 0; j < enemies.size(); ++j) {
                        if (bullets[i].sprite.getGlobalBounds().findIntersection(enemies[j].sprite.getGlobalBounds())) {
                            enemies[j].hp -= 1;
                            if (enemies[j].hp <= 0) {
                                enemies.erase(enemies.begin() + j);
                                score += 100;
                            }
                            hit = true;
                            break;
                        }
                    }
                }
                else if (bullets[i].sprite.getGlobalBounds().findIntersection(tankSprite.getGlobalBounds())) {
                    playerHp -= 20;
                    if (playerHp <= 0) state = GameState::GAMEOVER;
                    hit = true;
                }
                float by = bullets[i].sprite.getPosition().y;
                if (hit || by < -50.f || by > 1130.f) bullets.erase(bullets.begin() + i);
                else ++i;
            }
        }
        win.clear(sf::Color(45, 50, 40));
        if (state == GameState::MENU) {
            drawPixelText(win, "BLITZKRIEG ARENA", { 155.f, 340.f }, 8.f, sf::Color::White);
            win.draw(playBtn);
            drawPixelText(win, "PLAY", { 468.f, 539.f }, 6.f, sf::Color::White);
            drawPixelText(win, "WASD TO MOVE   SPACE TO SHOOT", { 245.f, 650.f }, 3.5f, sf::Color(200, 200, 200));
        }
        else if (state == GameState::PLAYING) {
            for (const auto& b : bullets) win.draw(b.sprite);
            for (const auto& e : enemies) {
                win.draw(e.sprite);
                sf::Vector2f ep = e.sprite.getPosition();
                float eh = e.sprite.getGlobalBounds().size.y / 2.f;
                hpBack.setSize({ 60.f, 6.f });
                hpBack.setFillColor(sf::Color(150, 30, 30));
                hpBack.setPosition({ ep.x - 30.f, ep.y - eh - 12.f });
                float enemyPct = (e.hp * 1.0f) / e.maxHp;
                hpFill.setSize({ 60.f * enemyPct, 6.f });
                hpFill.setFillColor(sf::Color(60, 220, 60));
                hpFill.setPosition(hpBack.getPosition());
                win.draw(hpBack);
                win.draw(hpFill);
            }
            win.draw(tankSprite);
            hpBack.setSize({ 260.f, 26.f });
            hpBack.setFillColor(sf::Color(150, 30, 30));
            hpBack.setPosition({ 25.f, 25.f });
            float playerPct = (std::max(0, playerHp) * 1.0f) / playerMaxHp;
            hpFill.setSize({ 260.f * playerPct, 26.f });
            hpFill.setFillColor(sf::Color(60, 220, 60));
            hpFill.setPosition({ 25.f, 25.f });
            win.draw(hpBack);
            win.draw(hpFill);
            drawPixelText(win, "HP", { 32.f, 60.f }, 3.f, sf::Color::White);
            drawPixelText(win, "SCORE: " + std::to_string(score), { 730.f, 28.f }, 4.f, sf::Color::White);
        }
        else if (state == GameState::GAMEOVER) {
            drawPixelText(win, "GAME OVER", { 325.f, 320.f }, 8.f, sf::Color(230, 70, 70));
            drawPixelText(win, "FINAL SCORE: " + std::to_string(score), { 340.f, 430.f }, 4.5f, sf::Color::White);
            win.draw(playBtn);
            drawPixelText(win, "RETRY", { 450.f, 539.f }, 6.f, sf::Color::White);
        }
        win.display();
    }
    return 0;
}