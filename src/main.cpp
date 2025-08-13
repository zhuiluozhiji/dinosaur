#include <SFML/Graphics/RectangleShape.hpp>
#include <cstddef>
#include <iostream>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

using namespace sf;
using namespace std;

#define JUMP_DURATION 60
#define SPACE_SPAWN 10
#define TREE_SPAWN 100
#define GRAVITY 10

int main()
{
    // create the window
    RenderWindow window(VideoMode(1500, 800), "My window");
    window.setFramerateLimit(60); // limit the frame rate to 60 FPS
//ground
    RectangleShape ground;
    ground.setSize(Vector2f(1500, 20));
    ground.setPosition(0, 600);
    ground.setFillColor(Color::Green);



//dino
    int traceTimer = 0; // the whole jumping action
    int trace;
    int jumpTimer = 0; // avoid mutiple space triggered
    Sprite dino;
    Texture dinoTex;
    if (!dinoTex.loadFromFile("Textures/dino.png")) {
        cout << "加载dino图片失败！" << endl;
    }
    dino.setTexture(dinoTex);
    dino.setScale(0.05f, 0.05f); // Scale down the dino sprite
    dino.setPosition(300.f - dino.getGlobalBounds().width / 2, ground.getPosition().y - dino.getGlobalBounds().height); // Center the dino sprite

//tree
    Sprite tree;
    Texture treeTex;
    vector<Sprite> trees;
    int treeSpawnTimer = 10; // Number of trees to create
    if (!treeTex.loadFromFile("Textures/tree.png")) {
        cout << "加载tree图片失败！" << endl;
    }
    tree.setTexture(treeTex);
    tree.setScale(0.1f, 0.1f); // Scale down the tree sprite
    tree.setPosition(900.f, ground.getPosition().y - tree.getGlobalBounds().height); // Center the tree sprite
    trees.push_back(tree);
    // run the program as long as the window is open
    while (window.isOpen())
    {
        // check all the window's events that were triggered since the last iteration of the loop
        Event event;
        while (window.pollEvent(event))
        {
            // "close requested" event: we close the window
            if (event.type == Event::Closed)
                window.close();
        }
//update

//tree
        for(size_t i = 0; i < trees.size(); ++i) {
            cout << "tree!" << endl;
            trees[i].move(-10.f, 0.f); // Move each tree to the left
            if(trees[i].getPosition().x < -trees[i].getGlobalBounds().width) {
                trees.erase(trees.begin() + i); // Remove the tree if it goes off-screen
            }
        }
        if(treeSpawnTimer < TREE_SPAWN) {
            treeSpawnTimer++;
        } else {
            // Spawn a new tree
            tree.setPosition(window.getSize().x, ground.getPosition().y - tree.getGlobalBounds().height); // Reset position for new tree
            trees.push_back(tree);
            treeSpawnTimer = 0; // Reset the timer
        }

//dino
        if(jumpTimer < SPACE_SPAWN){// space
            jumpTimer++;   
        }

        if(traceTimer > 0) {// junping process
            if(traceTimer <= JUMP_DURATION / 2) {
                dino.move(0.f, GRAVITY); // Move dino up
            } else {
                dino.move(0.f, -GRAVITY); // Move dino down
            }
            traceTimer--;
        }
        if(Keyboard::isKeyPressed(Keyboard::Space) && jumpTimer >= SPACE_SPAWN) {
            jumpTimer = 0; // Reset jump timer
            traceTimer = JUMP_DURATION;


            dino.move(0.f, 0.f); // Move dino to the left
        }
        


        // clear the window with black color
        window.clear(Color::Black);


        window.draw(ground);
        window.draw(dino);
        for(size_t i = 0; i < trees.size(); ++i) {
            window.draw(trees[i]);
        }


        window.display();
    }

    return 0;
}