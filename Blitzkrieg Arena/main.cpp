#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow win(sf::VideoMode({ 1080, 720 }), "Blitzkrieg Arena");
    while (win.isOpen()) {
        while (const auto ev = win.pollEvent()) {
            if (ev->is<sf::Event::Closed>())
                win.close();
        }
        win.clear(sf::Color::Blue);
        win.display();
    }
}
