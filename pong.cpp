#include <SFML/Graphics.hpp>
#include <sstream>
#include "Bat.h"
#include "Ball.h"

using namespace sf;

int main() {
    VideoMode vm(960, 540);
    RenderWindow window(vm, "Pong Game!");

    View view(FloatRect(0, 0, 960, 540));
    window.setView(view);

    int score = 0;
    int lives = 3;

    Bat bat(960 / 2, 540 - 20);
    Ball ball(960 / 2, 0);

    Clock clock;

    // HUD (text)
    Text hud;
    Font font;
    font.loadFromFile("font/KOMIKAP_.ttf");
    hud.setFont(font);
    hud.setCharacterSize(30);
    hud.setFillColor(Color::White);
    hud.setPosition(20, 20);

    // BACKGROUND SETUP
    Texture bgTexture;
    if (!bgTexture.loadFromFile("Ball_BK.png")) {
        return -1; // error loading image
    }

    Sprite bgSprite;
    bgSprite.setTexture(bgTexture);

    // Scale background to fit window
    bgSprite.setScale(
        (float)window.getSize().x / bgTexture.getSize().x,
        (float)window.getSize().y / bgTexture.getSize().y
    );

    while (window.isOpen()) {

        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape)) {
            window.close();
        }

        
        if (Keyboard::isKeyPressed(Keyboard::Left)) {
            bat.moveLeft();
        } else {
            bat.stopLeft();
        }

        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            bat.moveRight();
        } else {
            bat.stopRight();
        }

        Time dt = clock.restart();

        bat.update(dt);
        ball.update(dt);

        std::stringstream ss;
        ss << "Score: " << score << "   Lives: " << lives;
        hud.setString(ss.str());

        // Ball collision with walls
        if (ball.getPosition().left < 0 ||
            ball.getPosition().left + ball.getPosition().width > window.getSize().x) {
            ball.reboundSides();
        }

        if (ball.getPosition().top < 0) {
            ball.reboundBatorTop();
        }

        if (ball.getPosition().top > window.getSize().y) {
            ball.reboundBottom();
            lives--;

            if (lives < 1) {
                ss << "   GAME OVER!";
                hud.setString(ss.str());

                score = 0;
                lives = 3;
            }
        }

        // Ball hits bat
        if (ball.getPosition().intersects(bat.getPosition())) {
            ball.reboundBatorTop();
            score++;
        }

        window.clear();

        window.draw(bgSprite);             //  background first
        window.draw(hud);                  // text
        window.draw(bat.getShape());       // bat
        window.draw(ball.getShape());      // ball

        window.display();
    }

    return 0;
}