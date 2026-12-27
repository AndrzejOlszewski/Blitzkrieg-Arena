#include <SFML/Graphics.hpp>
#include <iostream>

int main() {

	sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzKriegArena");



	sf::Texture tank;
	sf::Texture M6Tank;
	sf::Clock clock;
	float speed = 300.f;

	if (!tank.loadFromFile("Assets/KV-2_preview.png"))
	{
		std::cout << "Error tank didnt load" << std::endl;
		return -1;
	}

	if (!M6Tank.loadFromFile("Assets/M-6_preview.png"))
	{
		std::cout << "Error M6 tank didnt load" << std::endl;
	}

	sf::Sprite tankSprite(tank);
	sf::Sprite m6TankSprite(M6Tank);

	while (win.isOpen())
	{
		float dt = clock.restart().asSeconds();

		while (const auto ev = win.pollEvent())
		{
			if (ev->is<sf::Event::Closed>()) {
				win.close();
			}
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) tankSprite.move({ 0.f, -speed * dt });
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) tankSprite.move({ 0.f,  speed * dt }); 
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) tankSprite.move({ -speed * dt, 0.f });
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) tankSprite.move({ speed * dt, 0.f });

		win.clear();
		win.draw(tankSprite);
		win.draw(m6TankSprite);
		win.display();
	}

	return 0;
}
