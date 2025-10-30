#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;

enum class GameState {
    MENU,
    PLAYING,
    SETTINGS,
    ABOUT,
    LOADGAME
};

int main()
{
    // Tạo cửa sổ game
    sf::RenderWindow window(sf::VideoMode({1600,900}), "Caro Game", sf::Style::Default,sf::State::Windowed);
    sf::Vector2u size = window.getSize();
    float Width = size.x;
    float Height = size.y;
    window.setFramerateLimit(60);

    // ===== Background =====
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile("../assets/bg.png"))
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
    Message.setCharacterSize(Height/20);
    Message.setFillColor(sf::Color::Green);
    Message.setString("Press Space to Play");
    Message.setPosition({ Width / 2 - 300, Height / 2 + 200 });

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
    GameState state = GameState::MENU;
    bool isPlaying = false;
    float speed = 400.f;
    sf::Clock clock;

    // ===== Đối tượng trong game =====
    sf::CircleShape circle(100.f);
    circle.setPosition({ 250, 250 });
    circle.setFillColor(sf::Color({ 255, 0, 0 }));
    circle.setOutlineThickness(10);
    circle.setOutlineColor({ 0, 255, 0 });
    circle.setOrigin({ circle.getRadius(), circle.getRadius() });

    //Menu setup
    vector<string> menuItems = { "New Game", "Load Game", "Settings","ABOUT", "Exit"};
    vector<sf::Text> texts;
    vector<sf::RectangleShape> boxes;
    int selected = 0;

    float startY = Height / 2.f - (menuItems.size() * (Height / 10.f)) / 2.f;
    float spacing = Height / 9;


    for (int i = 0; i < menuItems.size(); ++i)
    {
        float posY = startY + i * spacing +150;
        sf::Text text(font);
        text.setString(menuItems[i]);
        text.setCharacterSize(Height / 20);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin({ bounds.size.x / 2, bounds.size.y / 2 });
        text.setFillColor(i == selected ? sf::Color::Cyan : sf::Color::White);
        text.setPosition({ Width / 2,posY });
        texts.push_back(text);

        float boxWidth = Width / 3;
        float boxHeight = Height / 12;
        sf::RectangleShape box({ boxWidth,boxHeight });
        box.setOrigin({ boxWidth / 2,boxHeight / 2 });
        box.setPosition({ Width / 2,posY });

        if (i == selected) {
            box.setFillColor(sf::Color({ 100,100,255,180 }));
        }
        else {
            box.setFillColor(sf::Color({ 50,80,120,140 }));
        }
            box.setOutlineThickness(3);
            box.setOutlineColor(sf::Color::White);

            boxes.push_back(box);
    }

    sf::Text title(font);
    title.setString("CARO GAME");
    title.setCharacterSize(Height / 10);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({ titleBounds.size.x / 2, titleBounds.size.y / 2 });
    title.setPosition({ Width / 2.f, Height / 5.f });
    title.setFillColor(sf::Color::Yellow);
    title.setOutlineColor(sf::Color::Black);
    title.setOutlineThickness(6);

    // ===== Game Loop =====
    while (window.isOpen())
    {
        float deltatime = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    if (state == GameState::MENU) {
                        window.close();
                    }
                    else {
                        state == GameState::MENU;
                    }
                if (state == GameState::MENU) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::W) {
                        selected = (selected - 1 + texts.size()) % texts.size();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        selected = (selected + 1) % texts.size();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        sfx.play();
                        string chosen = menuItems[selected];
                        if (chosen == "New Game") {
                            state = GameState::PLAYING;
                            isPlaying = true;
                            circle.setPosition({ Width / 2,Height / 2 });
                        }
                        else if (chosen == "Exit") {
                            window.close();
                        }
                        else if (chosen == "Settings") state = GameState::SETTINGS;
                        else if (chosen == "About") state = GameState::ABOUT;
                        else if (chosen == "Load Game") state = GameState::LOADGAME;
                    }


                    //Update highlight
                    for (int i = 0; i < texts.size(); i++) {
                        bool isSelected = (i == selected);

                        texts[i].setFillColor(isSelected ? sf::Color::Cyan : sf::Color::White);

                        if (isSelected) {
                            boxes[i].setFillColor(sf::Color(100, 180, 255, 200)); // sáng hơn khi chọn
                            boxes[i].setScale({ 1.1f,1.1f });
                        }
                        else {
                            boxes[i].setFillColor(sf::Color(50, 80, 120, 140));
                            boxes[i].setScale({ 1,1 });
                        }
                    }
                }

                else if (state == GameState::PLAYING) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Space)
                    {
                        if (isPlaying)
                        {
                            Message.setString("Game Paused - Press Space to continue");
                            Message.setFillColor(sf::Color::Yellow);
                        }
                        else
                        {
                            Message.setString("Playing...");
                            Message.setFillColor(sf::Color::Green);
                        }
                        isPlaying = !isPlaying;
                    }
                }
            }
        }

        // ===== Logic game =====
        if (state == GameState::PLAYING && isPlaying)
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
        window.clear();           // xóa frame cũ
        window.draw(background);  // vẽ background
        if (state == GameState::MENU) {
            window.draw(title);// vẽ hình tròn khi chơi
            for (int i = 0;i<texts.size();i++) {
                window.draw(boxes[i]);
                window.draw(texts[i]);
            }
        }
        else if (state == GameState::PLAYING) {
            if (isPlaying) {
                window.draw(circle);
            }
            window.draw(Message); // vẽ chữ khi dừng
        }
        else {
            sf::Text Annouce(font);
            Annouce.setString("COMING SOON");
            Annouce.setPosition({ Width / 2 - 200,Height / 2 });
            Annouce.setCharacterSize(Height/10);
            Annouce.setFillColor(sf::Color::Red);
            window.draw(Annouce);
        }
        window.display();         // hiển thị khung hình mới
    }
}