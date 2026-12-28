#include <iostream>
#include <SFML/Graphics.hpp>

int main() {

	sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzkriegArena");

	sf::Texture tank;

	if (!tank.loadFromFile("Assets/KV-2_preview.png"))
	{
		std::cout << "Error tank did not load" << std::endl;

		return -1;
	}

	sf::Sprite tankSprite(tank);

	tankSprite.setPosition({ 500.f, 500.f });
	

	tankSprite.setRotation({ sf::degrees(180.f) });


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
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) tankSprite.move({ speed * dt, 0.0f });
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) tankSprite.move({ 0.f, -speed * dt });
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) tankSprite.move({ 0.f, speed * dt });

		win.clear();

		win.draw(tankSprite);
		win.display();
	}

	return 0;
}