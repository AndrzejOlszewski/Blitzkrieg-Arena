#include <SFML/Graphics.hpp>
#include <iostream>

int main() {

	sf::RenderWindow win(sf::VideoMode({ 1080, 1080 }), "BlitzKrieg Arena");

	while (win.isOpen())
	{
		while (const auto ev = win.pollEvent()) {
			if (ev->is<sf::Event::Closed>())
			{
				win.close();
			}
		}

		win.clear();
		win.display();



	}
	

	return 0;
}