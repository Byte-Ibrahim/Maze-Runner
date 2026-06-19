#include <iostream>
#include<sstream>
#include<fstream>
#include<vector>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
using namespace std;
using namespace sf;

int main()
{
    // Score system
    int score = 0;
    // lives
    int lives = 3;
    // File position
     Vector2f fplayer;
     string option;
    bool jump=false;
    Clock jumptimer;
    bool flag = true;
    ofstream file("game.txt");
    while(flag){
    char choice;
    string name;
    cout << "Enter your name : ";
    cin >> name;
    int hscore = -100;
    RenderWindow window(VideoMode(Vector2u(1400, 1000)), "--Ronaldo Maze Runner--", Style::Close | Style::Titlebar | Style::Default);
    RenderWindow UI(VideoMode(Vector2u(1000, 700)), "UI", Style::Close | Style::Default);
    // Maze layout
    vector<vector<int>> maze =
    {
           { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
           { 1, 0, 0, 0, 1, 0, 1, 0, 0, 1 },
           { 1, 0, 1, 0, 1, 0, 1, 1, 0, 1 },
           { 1, 0, 1, 0, 2, 0, 0, 3, 0, 1 },
           { 1, 2, 1, 1, 1, 1, 1, 1, 0, 1 },
           { 1, 0, 0, 0, 0, 0, 2, 1, 0, 1 },
           { 1, 1, 1, 0, 1, 0, 1, 1, 0, 1 },
           { 1, 0, 0, 0, 1, 0, 0, 0, 0, 1 },
           { 1, 0, 1, 1, 1, 1, 1, 1, 0, 1 },
           { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
    };
    // Background music and suiii
    Music music;
    if (!music.openFromFile("CL.ogg")) {
        cout << "Failed to load music file!\n";
        return -1;
    }
    music.play();
    SoundBuffer buffer;
    if (!buffer.loadFromFile("sui.ogg")) {
        cout << "Failed to load sound file!\n";
        return -1;
    }
    Sound sound(buffer);

    SoundBuffer buffer2;
    if (!buffer2.loadFromFile("messi.ogg")) {
        cout << "Failed to load sound 2 file!\n";
        return -1;
    }
    Sound sound2(buffer2);
    // Load background image
    Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("background.jpg")) {
        cout << "Error: Could not load background image!" << endl;
        return -1;
    }
    Sprite backgroundSprite(backgroundTexture);
    backgroundSprite.setScale(Vector2f(
        static_cast<float>(UI.getSize().x) / backgroundTexture.getSize().x,
        static_cast<float>(UI.getSize().y) / backgroundTexture.getSize().y
    ));


    Font font;
    font.openFromFile("font2.ttf");
    Text button1(font);
    button1.setString("Easy; Press E");
    button1.setCharacterSize(32);
    button1.setFillColor(Color::White);
    button1.setPosition(Vector2f(100.f, 500.f));

    // Configure button 2
    Text button2(font);
    button2.setString("Medium; Press M");
    button2.setCharacterSize(32);
    button2.setFillColor(Color::Yellow);
    button2.setPosition(Vector2f(100.f, 540.f));

    //  Configure button 3
    Text button3(font);
    button3.setString("Hard; Press H");
    button3.setCharacterSize(32);
    button3.setFillColor(Color::Cyan);
    button3.setPosition(Vector2f(100.f, 580.f));

//     Configure button 4
    /*Text button4;
    button4.setFont(font);
    button4.setString("Highest Score");
    button4.setCharacterSize(32);
    button4.setFillColor(Color::Blue);
    button4.setPosition(1.f, 620.f);*/
    // Load all textures first
    Texture playerTexture;
    playerTexture.loadFromFile("ronaldo.png");
    Texture mazeTexture;
    mazeTexture.loadFromFile("wall.png");
    Texture footballTexture;
    footballTexture.loadFromFile("football.png");
    Texture goalpostTexture;
    goalpostTexture.loadFromFile("goalpost.jpg");
    Texture messi;
    messi.loadFromFile("messi.png");
    Texture cupTexture;
    cupTexture.loadFromFile("Cup.png");
    
    // Create sprites with textures
    Sprite player(playerTexture);
    Sprite cup(cupTexture);
    Sprite wallSprite(mazeTexture);
    Sprite football(footballTexture);
    Sprite fire(mazeTexture);
    Sprite teleport(mazeTexture);
    Sprite goalpost(goalpostTexture);
    int  cellWidth = window.getSize().x / (maze[0].size()); // Width of each cell
    int  cellHeight = window.getSize().y / (maze.size());
    goalpost.setScale(Vector2f(
        static_cast<float>(cellWidth) / goalpostTexture.getSize().x,
        static_cast<float>(cellHeight) / goalpostTexture.getSize().y
    ));
    while (UI.isOpen())
    {
        while (auto event = UI.pollEvent())
        {
            if (event->is<Event::Closed>())
            {
                UI.close();
                cout << "UI is closed!";
                char ar;
                do {
                    cout << "Start over again (Y/N) : ";
                    cin >> ar;
                } while (ar != 'n' && ar != 'N' && ar != 'y' && ar != 'Y');
                if (ar == 'n' || ar == 'N') {
                    flag = false;
                }
            }
        }
        
        if (Keyboard::isKeyPressed(Keyboard::Key::E))
        {
            option = "Easy";
            maze =
            {
               { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
               { 1, 0, 0, 0, 1, 0, 1, 0, 0, 1 },
               { 1, 0, 1, 0, 1, 0, 1, 1, 0, 1 },
               { 1, 0, 1, 0, 2, 0, 0, 3, 0, 1 },
               { 1, 2, 1, 1, 1, 1, 1, 1, 0, 1 },
               { 1, 0, 0, 0, 0, 0, 2, 1, 0, 1 },
               { 1, 1, 1, 0, 1, 0, 1, 1, 0, 1 },
               { 1, 0, 0, 0, 1, 0, 0, 0, 0, 1 },
               { 1, 0, 1, 1, 1, 1, 1, 1, 0, 1 },
               { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
            };

           // Height of each cell
            goalpost.setPosition(Vector2f(7 * cellWidth, 7 * cellHeight));
            UI.close();
            break;
        }

        else if (Keyboard::isKeyPressed(Keyboard::Key::M))
        {
            option = "Medium";
            maze =
            {
                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 2, 1},
                {1, 0, 1, 1, 0, 1, 0, 1, 1, 3, 0, 1},
                {1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 1},
                {1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1},
                {1, 0, 0, 0, 1, 0, 0, 2, 0, 1, 0, 1},
                {1, 1, 1, 0, 3, 0, 1, 1, 1, 1, 0, 1},
                {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
                {1, 0, 1, 1, 1, 0, 1, 3, 1, 1, 0, 1},
                {1, 0, 2, 0, 1, 0, 0, 0, 0, 1, 2, 1},
                {1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1},
                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
            };
            cellWidth = window.getSize().x / (maze[0].size()); // Width of each cell
            cellHeight = window.getSize().y / (maze.size());
            goalpost.setPosition(Vector2f(9 * cellWidth, 9 * cellHeight)); // destination set
            UI.close();
            /*goalpost.setScale(
                static_cast<float>(cellWidth) / goalpostTexture.getSize().x,
                static_cast<float>(cellHeight) / goalpostTexture.getSize().y
            );*/
            break;
        }

        else if (Keyboard::isKeyPressed(Keyboard::Key::H))
        {
            option = "Hard";
            maze = {
            {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
            {1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 5, 0, 0, 1, 0, 1},
            {1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1},
            {1, 0, 0, 1, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 0, 5, 1},
            {1, 2, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
            {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 1},
            {1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1},
            {1, 0, 0, 2, 0, 0, 3, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1},
            {1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
            {1, 0, 0, 0, 0, 1, 0, 1, 3, 1, 0, 0, 0, 0, 0, 3, 1},
            {1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1},
            {1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 1, 0, 1},
            {1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1},
            {1, 2, 0, 4, 0, 1, 0, 3, 0, 0, 2, 0, 0, 0, 0, 0, 1},
            {1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1},
            {1, 1, 1, 1, 0, 3, 0, 0, 2, 1, 1, 1, 1, 1, 0, 1, 1},
            {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
            };

            cellWidth = window.getSize().x / (maze[0].size()); // Width of each cell
            cellHeight = window.getSize().y / (maze.size());   // Height of each cell
            goalpost.setPosition(Vector2f(13 * cellWidth, 13 * cellHeight));
            UI.close();
            break;
        }
        else if (Keyboard::isKeyPressed(Keyboard::Key::R)) {
            ifstream file;         
        }
        UI.clear(Color::White);
        UI.draw(backgroundSprite);
        UI.draw(button1);
        UI.draw(button2);
        UI.draw(button3);
       // UI.draw(button4);

        // Display the rendered frame
        UI.display();
    }
    if (Keyboard::isKeyPressed(Keyboard::Key::E) || Keyboard::isKeyPressed(Keyboard::Key::M) || Keyboard::isKeyPressed(Keyboard::Key::H)) {

        while (window.isOpen()) {
            while (auto event = window.pollEvent())
            {
                if (event->is<Event::Closed>())
                {
                    window.close();
                    cout << "Gameee is closed!";
                    
                }

            }
            // Goalpost initialization
            // Player initialization
            player.setPosition(Vector2f(cellWidth, cellHeight));
            player.setScale(Vector2f(0.20f, 0.20f));
            Clock clock;
            Font font;
            font.openFromFile("font.ttf");
            Text timerText(font);
            timerText.setCharacterSize(24);
            timerText.setFillColor(Color::White);
            timerText.setPosition(Vector2f(1250.f, 0.f));

           
            // Text for displaying score
            Font font2;
            font2.openFromFile("font.ttf");

            Text scoreText(font2);
            scoreText.setCharacterSize(24);
            scoreText.setFillColor(Color::White);
            scoreText.setPosition(Vector2f(0, 0)); // Top-left corner

            Text LivesText(font2);
            LivesText.setCharacterSize(32);
            LivesText.setFillColor(Color::White);
            LivesText.setPosition(Vector2f(0, 850.f)); // Top-left corner

            Sprite HighestScore(mazeTexture);
            Text hText(font2);
            hText.setCharacterSize(24);
            hText.setFillColor(Color::Green);
            hText.setPosition(Vector2f(1200.f, 850.f));
            while (window.isOpen())
            {
                while (auto event = window.pollEvent())
                {
                    if (event->is<Event::Closed>())
                    {
                        cout << "Game closed!";
                        window.close();
                    }

                }
                Vector2f newPosition = player.getPosition();
                bool canMove = true;
                // Handle movement inputs
                if (Keyboard::isKeyPressed(Keyboard::Key::W) || Keyboard::isKeyPressed(Keyboard::Key::Up))
                {
                    newPosition.y -= 0.9f; // Move Up
                }
                if (Keyboard::isKeyPressed(Keyboard::Key::S) || Keyboard::isKeyPressed(Keyboard::Key::Down))
                {
                    newPosition.y += 0.9f; // Move Down
                }
                if (Keyboard::isKeyPressed(Keyboard::Key::D) || Keyboard::isKeyPressed(Keyboard::Key::Right))
                {
                    newPosition.x += 0.9f; // Move Right
                }
                if (Keyboard::isKeyPressed(Keyboard::Key::A) || Keyboard::isKeyPressed(Keyboard::Key::Left))
                {
                    newPosition.x -= 0.9f; // Move Left
                }
                if (Keyboard::isKeyPressed(Keyboard::Key::Space)) {
                    if (!jump) {
                        jump = true;
                        jumptimer.restart();
                        player.setScale(Vector2f(0.3f, 0.3f));
                    }
                }
                if (Keyboard::isKeyPressed(Keyboard::Key::Escape)) {
                    window.close();
                    file << score << endl;
                    file << lives << endl;
                    fplayer = player.getPosition();

                }
                // Collision detection for walls
                for (int row = 0; row < maze.size(); ++row)
                {
                    for (int col = 0; col < maze[row].size(); ++col)
                    {
                        if (maze[row][col] == 1) { // Wall check
                            Sprite tempWallSprite(mazeTexture);
                            tempWallSprite.setPosition(Vector2f(col * cellWidth, row * cellHeight));
                            tempWallSprite.setScale(Vector2f(
                                static_cast<float>(cellWidth) / mazeTexture.getSize().x,
                                static_cast<float>(cellHeight) / mazeTexture.getSize().y
                            ));

                            // Check if the player's new position collides with this wall
                            auto wallBounds = tempWallSprite.getGlobalBounds();
                            auto playerBounds = player.getGlobalBounds();
                            if (wallBounds.position.x < playerBounds.position.x + playerBounds.size.x &&
                                wallBounds.position.x + wallBounds.size.x > playerBounds.position.x &&
                                wallBounds.position.y < playerBounds.position.y + playerBounds.size.y &&
                                wallBounds.position.y + wallBounds.size.y > playerBounds.position.y)
                            {
                                canMove = false;
                                break;
                            }
                        }
                    }
                    if (!canMove) break; // Exit outer loop if collision detected
                }

                // Update position only if there's no collision
                if (canMove)
                {
                    player.setPosition(newPosition);
                }
                // Check if player reaches the goalpost
                {
                    auto goalBounds = goalpost.getGlobalBounds();
                    auto playerBounds = player.getGlobalBounds();
                    if (goalBounds.position.x < playerBounds.position.x + playerBounds.size.x &&
                        goalBounds.position.x + goalBounds.size.x > playerBounds.position.x &&
                        goalBounds.position.y < playerBounds.position.y + playerBounds.size.y &&
                        goalBounds.position.y + goalBounds.size.y > playerBounds.position.y)
                    {
                        cout << "NISHANI AQAL WALON KELIYE HAI!!!!!!!!!!!!"<< endl;
                        cout << "Player " << name << " has scored " << score << endl;
                        cout << "The highest score is " << hscore << endl;
                        file << "Player " << name << " has scored " << score <<" in " <<option<< " level with " << lives << " lives remaining.";
                        file.close();
                        window.close(); // End the game
                    }
                }

                window.clear(Color::White);
                
                for (int row = 0; row < maze.size(); ++row)
                {
                    for (int col = 0; col < maze[row].size(); ++col)
                    {
                        if (maze[row][col] == 1) { // Draw walls
                            wallSprite.setPosition(Vector2f(col * cellWidth, row * cellHeight));
                            wallSprite.setScale(Vector2f(
                                static_cast<float>(cellWidth) / mazeTexture.getSize().x,
                                static_cast<float>(cellHeight) / mazeTexture.getSize().y
                            ));
                            window.draw(wallSprite);
                        }
                        else if (maze[row][col] == 2) { // Draw footballs
                            football.setPosition(Vector2f(col * cellWidth, row * cellHeight));
                            football.setScale(Vector2f(0.08f, 0.08f));
                            window.draw(football);

                            // Check if player collects the football
                            auto playerBounds = player.getGlobalBounds();
                            auto footballBounds = football.getGlobalBounds();
                            if (playerBounds.position.x < footballBounds.position.x + footballBounds.size.x &&
                                playerBounds.position.x + playerBounds.size.x > footballBounds.position.x &&
                                playerBounds.position.y < footballBounds.position.y + footballBounds.size.y &&
                                playerBounds.position.y + playerBounds.size.y > footballBounds.position.y)
                            {
                                score = score + 10;        // Increment the score
                                maze[row][col] = 0;       // Mark this cell as empty
                              //  cout << "Score: " << score << endl;
                                sound.play();
                            }
                        }
                        else if (maze[row][col] == 3) { //Draw messi
                            fire.setTexture(messi);
                            fire.setPosition(Vector2f(col * cellWidth, row * cellHeight));
                            fire.setScale(Vector2f(0.20f, 0.20f));

                            if (player.getGlobalBounds().position.x < fire.getGlobalBounds().position.x + fire.getGlobalBounds().size.x &&
                                player.getGlobalBounds().position.x + player.getGlobalBounds().size.x > fire.getGlobalBounds().position.x &&
                                player.getGlobalBounds().position.y < fire.getGlobalBounds().position.y + fire.getGlobalBounds().size.y &&
                                player.getGlobalBounds().position.y + player.getGlobalBounds().size.y > fire.getGlobalBounds().position.y)
                            {
                                score = score - 5;            // Decrement the score
                                maze[row][col] = 0;       // Mark this cell as empty
                              //  cout << "Score: " << score << endl;
                                sound2.play();
                                lives = lives - 1;
                            }
                            window.draw(fire);
                        }
                        else if (maze[row][col] == 5) { // Draw Ballon D'or
                            cup.setPosition(Vector2f(col * cellWidth, row * cellHeight));
                            cup.setScale(Vector2f(0.24f, 0.24f));
                            window.draw(cup);

                            // Check if player collects the football
                            if (player.getGlobalBounds().position.x < cup.getGlobalBounds().position.x + cup.getGlobalBounds().size.x &&
                                player.getGlobalBounds().position.x + player.getGlobalBounds().size.x > cup.getGlobalBounds().position.x &&
                                player.getGlobalBounds().position.y < cup.getGlobalBounds().position.y + cup.getGlobalBounds().size.y &&
                                player.getGlobalBounds().position.y + player.getGlobalBounds().size.y > cup.getGlobalBounds().position.y)
                            {
                                score = score + 50;        // Increment the score
                                maze[row][col] = 0;       // Mark this cell as empty
                                cout << "Score: " << score << endl;
                                lives += 1;
                                sound.play();

                            }
                        }
                        if (lives == 0) {
                            window.close();
                            break;
                           
                            
                        }
                        if (jump && jumptimer.getElapsedTime().asSeconds() >= 1.0f) {
                            jump = false;
                            player.setScale(Vector2f(0.20f, 0.20f));
                        }
                        if (score > hscore) {
                            
                            hscore = score;
                        }
                    }
                }
                // Keep the program running to hear the music
                // Update and draw the score
                scoreText.setString("Score: " + to_string(score));
                window.draw(scoreText);
                LivesText.setString("Lives: " + to_string(lives));
                window.draw(LivesText);
                hText.setString("Highscore: " + to_string(hscore));
                window.draw(hText);
                // Draw the player and goalpost
                ostringstream cout;  // Time count
                Time elapsed = clock.getElapsedTime();
                cout << "Time: " << elapsed.asSeconds() << " s";
                
                timerText.setString(cout.str());
                window.draw(timerText);
                window.draw(goalpost);
                window.draw(player);
                window.display();
            }
        }
        
       // file << "Lives remaining are " << lives << endl;
        char al;
        do {
            cout << "Do u want to play another game (Y/N) : ";
            cin >> al;
            score = 0;
            lives = 3;
        } while (al != 'n' && al != 'N' && al != 'y' && al != 'Y');
        if (al == 'n' || al == 'N') {
            flag = false;
        }
    }
    }
    return 0;
}
