#include <SFML/Graphics.hpp>
#include <iostream>

int main() {

	sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzKriegArena");

	sf::Texture tank;

	if (!tank.loadFromFile("Assets/KV-2_preview.png")) {
		std::cout << "Sorry error didnt load the tank" << std::endl;
	}

	sf::Sprite tankSprite(tank);

	tankSprite.setPosition({ 500.f, 500.f });

	tankSprite.setRotation({ sf::degrees(180.f) });


	sf::CircleShape bullet(6.f);
	bullet.setFillColor(sf::Color::Yellow);
	bool isShooting = true;

	sf::Clock clock;
	float speed = 300.f;
	

	while (win.isOpen())
	{
		float dt = clock.restart().asSeconds();
		while (const auto ev = win.pollEvent()) {
			if (ev->is<sf::Event::Closed>())
			{
				win.close();
			}
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) tankSprite.move({ -speed * dt, 0.f });
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) tankSprite.move({ speed * dt, 0.f });
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) tankSprite.move({ 0.f, -speed * dt });
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) tankSprite.move({ 0.f, speed * dt });

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && !isShooting)
		{
			isShooting = true;
			bullet.setPosition(tankSprite.getPosition() + sf::Vector2{ -65.f, -130.f });
		}

		if (isShooting)
		{
			bullet.move({ 0.f, -800.f * dt });
			if (bullet.getPosition().y < 0.f) isShooting = false;
			
		}


		win.clear();

		win.draw(tankSprite);
		if (isShooting) win.draw(bullet);
		win.display();
	}


	return 0;
}