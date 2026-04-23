#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <string>
#include <optional>
#include <vector>

sf::Color randomColor() {
    return sf::Color(
        50 + std::rand() % 206,
        50 + std::rand() % 206,
        50 + std::rand() % 206
    );
}

int main() {
       
    std::srand(static_cast<unsigned>(std::time(nullptr)));
     sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML lesson");
   sf::CircleShape ball(30.f);
    float radius = 30.f;
    sf::Vector2f position{100.f, 100.f};
    sf::Vector2f velocity{160.f, 120.f};
    sf::Color color = sf::Color::Green;
    const float windowWidth = 800.f;
    const float windowHeight = 600.f;
    
   
    ball.setPosition(position);
    ball.setFillColor(color);

        sf::Font font("assets/fonts/NotoSans-Regular.ttf");
sf::Text label(font, "Bounces: 0", 24);
label.setPosition({20.f, 20.f});

    window.setFramerateLimit(60);
    sf::Clock clock;

    sf::FloatRect playArea({50.f, 50.f}, {700.f, 500.f});

    sf::RectangleShape border(playArea.size);
    border.setPosition(playArea.position);
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineThickness(3.f);
    border.setOutlineColor(sf::Color(220, 220, 220));

    int wallBounces = 0;



    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
// 2. Update

    position += velocity * dt;
    ball.setPosition(position);
    bool bounced = false;


    if (position.x <= playArea.position.x) 
    {
        position.x = playArea.position.x;
        velocity.x = -velocity.x;
        bounced = true;
    }

    if (position.x + 2.f * radius >= playArea.position.x + playArea.size.x) 
    {
        position.x = playArea.position.x + playArea.size.x - 2.f * radius;
        velocity.x = -velocity.x;
        bounced = true;
    }

    if (position.y <= playArea.position.y) 
    {
        position.y = playArea.position.y;
        velocity.y = -velocity.y;
        bounced = true;
    }

    if (position.y + 2.f * radius >= playArea.position.y + playArea.size.y) 
    {
        position.y = playArea.position.y + playArea.size.y - 2.f * radius;
        velocity.y = -velocity.y;
        bounced = true;
    }
    ball.setPosition(position);



    float accel = 300.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        velocity.x -= accel * dt;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        velocity.x += accel * dt;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        velocity.y -= accel * dt;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        velocity.y += accel * dt;
    }

    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) 
    {
        color = randomColor();
        ball.setFillColor(color);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
    {
        position = {100.f, 100.f};
        velocity = {160.f, 120.f};
        wallBounces = 0;
    }


    float maxSpeed = 550.f;

    if (velocity.x > maxSpeed) velocity.x = maxSpeed;
    if (velocity.x < -maxSpeed) velocity.x = -maxSpeed;
    if (velocity.y > maxSpeed) velocity.y = maxSpeed;
    if (velocity.y < -maxSpeed) velocity.y = -maxSpeed;

    velocity *= 0.99f;

    
    if (bounced) 
    {
        color = randomColor();
        ball.setFillColor(color);
        wallBounces++;
         window.setTitle("Bounces: " + std::to_string(wallBounces));
         label.setString("Bounces: " + std::to_string(wallBounces));
    }


//3. Render
    window.clear(sf::Color(30, 30, 30));
    window.draw(ball);
    window.draw(border);
    window.draw(label);
    
    window.display();
    }

    return 0;
}