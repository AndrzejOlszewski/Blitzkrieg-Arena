#include <SFML/Graphics.hpp>
#include <iostream>

int main() {

	sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzKriegArena");

	sf::Texture tank;
	sf::Clock clock;
	float speed = 300.f;

	// Removed the semicolon at the end of the if line
	if (!tank.loadFromFile("Assets/KV-2_preview.png"))
	{
		std::cout << "Error tank didnt load" << std::endl;
		return -1;
	}

	sf::Sprite tankSprite(tank);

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
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) tankSprite.move({ 0.f,  speed * dt }); // Positive Y = Down
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) tankSprite.move({ -speed * dt, 0.f });
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) tankSprite.move({ speed * dt, 0.f }); // Positive X = Right

		win.clear();
		win.draw(tankSprite);
		win.display();
	}

	return 0;
}
