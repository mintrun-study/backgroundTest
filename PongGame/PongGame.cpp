#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;

int main()
{
    // Tạo cửa sổ game
    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "It's work", sf::Style::Default,sf::State::Fullscreen);
    sf::Vector2u size = window.getSize();
    float Width = size.x;
    float Height = size.y;

    // ===== Background =====
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile("../assets/fruit.jpg"))
    {
        cerr << "Không thể load ảnh background.jpg trong folder assets!\n";
        return EXIT_FAILURE;
    }
    sf::Sprite background(bgTexture);

    // Scale ảnh để khớp với kích thước cửa sổ
    sf::Vector2u texSize = bgTexture.getSize();
    float scaleX = static_cast<float>(Width) / texSize.x;
    float scaleY = static_cast<float>(Height) / texSize.y;
    background.setScale({ scaleX, scaleY });

    // ===== Font và Text =====
    sf::Font font;
    if (!font.openFromFile("../assets/ARCADECLASSIC.TTF")) return EXIT_FAILURE;

    sf::Text Message(font);
    Message.setFont(font);
    Message.setCharacterSize(60);
    Message.setFillColor(sf::Color::Green);
    Message.setString("Press Space to Play");
    Message.setPosition({ Width / 2 - 250, Height / 2 + 100 });

    // ===== Âm thanh =====
    sf::SoundBuffer move;
    if (!move.loadFromFile("../assets/newmove.wav"))
    {
        cerr << "Không thể load file newmove.wav\n";
        return EXIT_FAILURE;
    }
    sf::Sound sfx(move);

    sf::Music music;
    if (!music.openFromFile("../assets/chillmusic.mp3"))
    {
        cerr << "Không thể mở chillmusic.mp3\n";
        return EXIT_FAILURE;
    }
    music.setLooping(true);
    music.play();

    // ===== Game State =====
    bool isPlaying = false;

    // ===== Đối tượng trong game =====
    sf::CircleShape circle(100.f);
    circle.setPosition({ 250, 250 });
    circle.setFillColor(sf::Color({ 255, 0, 0 }));
    circle.setOutlineThickness(10);
    circle.setOutlineColor({ 0, 255, 0 });
    circle.setOrigin({ circle.getRadius(), circle.getRadius() });

    float speed = 400.f;
    sf::Clock clock;
    float deltatime = 0;

    // ===== Game Loop =====
    while (window.isOpen())
    {
        deltatime = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    window.close();

                if (keyPressed->scancode == sf::Keyboard::Scancode::Space)
                {
                    if (isPlaying)
                    {
                        isPlaying = false;
                        Message.setString("Game Paused - Press Space to continue");
                        Message.setFillColor(sf::Color::Yellow);
                    }
                    else
                    {
                        isPlaying = true;
                        circle.setPosition({ Width / 2, Height / 2 });
                        Message.setString("Playing...");
                        Message.setFillColor(sf::Color::Green);
                    }
                }
            }

            // Nếu người dùng resize cửa sổ → scale lại background
            if (const auto* resized = event->getIf<sf::Event::Resized>())
            {
                sf::Vector2u newSize(resized->size.x, resized->size.y);
                float newScaleX = static_cast<float>(newSize.x) / texSize.x;
                float newScaleY = static_cast<float>(newSize.y) / texSize.y;
                background.setScale({ newScaleX, newScaleY });
            }
        }

        // ===== Logic game =====
        if (isPlaying)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S))
            {
                circle.move({ 0, speed * deltatime });
                sfx.play();
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W))
            {
                circle.move({ 0, -speed * deltatime });
                sfx.play();
            }

            if (circle.getPosition().y >= Height)
            {
                Message.setString("End Game, Press Space to Restart");
                isPlaying = false;
            }
        }

        // ===== Render =====
        // ===== Render (phần bị thiếu của em) =====
        window.clear();           // xóa frame cũ
        window.draw(background);  // vẽ background
        if (isPlaying)
            window.draw(circle);  // vẽ hình tròn khi chơi
        else
            window.draw(Message); // vẽ chữ khi dừng
        window.display();         // hiển thị khung hình mới
    }
}