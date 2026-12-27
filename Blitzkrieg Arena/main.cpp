#include <SFML/Graphics.hpp>
#include <iostream>

int main() {

	sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzKrieg Arena");

	sf::Texture Tank;

	if (!Tank.loadFromFile("Assets/KV-2_preview.png"))
	{
		std::cout << "Error tank didnt load" << std::endl;
	}

	sf::Sprite TankSprite(Tank);

	while (win.isOpen())
	{
		while (const auto ev = win.pollEvent()) {
			if (ev->is<sf::Event::Closed>())
			{
				win.close();
			}
		}

		win.clear();
		win.draw(TankSprite);
		win.display();
	}

	return 0;
}