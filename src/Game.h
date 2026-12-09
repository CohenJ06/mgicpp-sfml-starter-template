
#ifndef SFML_GAME_H
#define SFML_GAME_H

#include <SFML/Graphics.hpp>

class Game
{
 public:
  Game(sf::RenderWindow& window);
  ~Game();
  bool init();
  void update(float dt);
  void render();
  void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
  void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
  void keyPressed(const sf::Event::KeyPressed* event);
  void keyReleased(const sf::Event::KeyReleased* event);

 private:
  sf::RenderWindow& window;

  sf::Texture background_texture;
  sf::Texture animals[3];
  sf::Texture passports[3];
  sf::Texture acceptButton_texture;
  sf::Texture rejectButton_texture;
  sf::Texture rejectStamp_texture;
  sf::Texture acceptStamp_texture;
  sf::Texture startButton_texture;

  sf::Font font;

  sf::Sprite* background = nullptr;
  sf::Sprite* character = nullptr;
  sf::Sprite* passport = nullptr;
  sf::Sprite* dragged = nullptr;
  sf::Sprite* acceptButton = nullptr;
  sf::Sprite* rejectButton = nullptr;
  sf::Sprite* rejectStamp = nullptr;
  sf::Sprite* acceptStamp = nullptr;
  sf::Sprite* startButton = nullptr;

  sf::String score;

  sf::Vector2f dragOffset;
  sf::Vector2f stampOffset = { 100.f, 150.f };
  
  void newCustomer();
  void dragSprite(sf::Sprite* sprite);
 
  bool shouldAccept = false;
  int score = 0;
  bool buttonClicked = false;
  bool animalAccepted = false;

  enum GameState{MENU, PLAYING, WIN, LOSE, INSTRUCTIONS};
  GameState state = MENU;



};

#endif // SFML_GAME_H
