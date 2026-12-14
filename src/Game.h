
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

  enum GameState{MENU, PLAYING, PAUSED, WIN, LOSE, SETTINGS};
  GameState state = MENU;
  GameState previousState = MENU;

  sf::Texture background_texture;
  sf::Texture animals[3];
  sf::Texture passports[3];
  sf::Texture acceptButton_texture;
  sf::Texture rejectButton_texture;
  sf::Texture rejectStamp_texture;
  sf::Texture acceptStamp_texture;
  sf::Texture startButton_texture;
  sf::Texture quitButton_texture;
  sf::Texture optionsButton_texture;

  sf::Font font;
  sf::Text* titleText = nullptr;

  sf::Sprite* background = nullptr;
  sf::Sprite* character = nullptr;
  sf::Sprite* passport = nullptr;
  sf::Sprite* dragged = nullptr;
  sf::Sprite* acceptButton = nullptr;
  sf::Sprite* rejectButton = nullptr;
  sf::Sprite* rejectStamp = nullptr;
  sf::Sprite* acceptStamp = nullptr;
  sf::Sprite* startButton = nullptr;
  sf::Sprite* quitButton = nullptr;
  sf::Sprite* optionsButton = nullptr;

  sf::Vector2f dragOffset;
  sf::Vector2f stampOffset = { 100.f, 150.f };
  
  void newCustomer();
  void dragSprite(sf::Sprite* sprite);
  
  void setState(GameState newState);
  void startNewGame();
  void centreSprites(sf::Sprite* sprite, float row);
  void centreText(sf::Text* text, sf::Vector2f position);
  bool isClicked(sf::Sprite* sprite, sf::Vector2f mouse);
 
  bool shouldAccept = false;
  int score = 0;
  bool buttonClicked = false;
  bool animalAccepted = false;

};

#endif // SFML_GAME_H
