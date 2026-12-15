
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL));
}


Game::~Game()
{
	delete character;
	delete passport;
	delete background;
	delete acceptButton;
	delete rejectButton;
	delete rejectStamp;
	delete acceptStamp;
	delete startButton;
	delete optionsButton;
	delete quitButton;
	delete titleText;
}

bool Game::init()
{
	background_texture.loadFromFile("../Data/Images/WhackaMole Worksheet/background.png");
	animals[0].loadFromFile("../Data/Images/Critter Crossing/elephant.png");
	animals[1].loadFromFile("../Data/Images/Critter Crossing/moose.png");
	animals[2].loadFromFile("../Data/Images/Critter Crossing/penguin.png");
	passports[0].loadFromFile("../Data/Images/Critter Crossing/elephant passport.png");
	passports[1].loadFromFile("../Data/Images/Critter Crossing/moose passport.png");
	passports[2].loadFromFile("../Data/Images/Critter Crossing/penguin passport.png");
	acceptButton_texture.loadFromFile("../Data/Images/Critter Crossing/accept button.png");
	rejectButton_texture.loadFromFile("../Data/Images/Critter Crossing/reject button.png");
	acceptStamp_texture.loadFromFile("../Data/Images/Critter Crossing/accept.png");
	rejectStamp_texture.loadFromFile("../Data/Images/Critter Crossing/reject.png");
	startButton_texture.loadFromFile("../Data/Images/My_art/StartButton.png");
	quitButton_texture.loadFromFile("../Data/Images/My_art/quitButton.png");
	optionsButton_texture.loadFromFile("../Data/Images/My_art/optionsButton.png");
	font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf");

	titleText = new sf::Text(font, "", 64);
	acceptButton = new sf::Sprite (acceptButton_texture);
	rejectButton = new sf::Sprite(rejectButton_texture);
	background = new sf::Sprite(background_texture);
	acceptStamp = new sf::Sprite(acceptStamp_texture);
	rejectStamp = new sf::Sprite(rejectStamp_texture);
	startButton = new sf::Sprite(startButton_texture);
	quitButton = new sf::Sprite(quitButton_texture);
	optionsButton = new sf::Sprite(optionsButton_texture);
    character = new sf::Sprite(animals[rand() % 3]);
    passport = new sf::Sprite(passports[rand() % 3]);

	startButton->setScale({ 5,5 });
	optionsButton->setScale({ 5,5 });
	quitButton->setScale({ 5,5 });

	newCustomer();
	setState(MENU);
    return true;
}

void Game::update(float dt)
{

	if (state == PLAYING) {
		dragSprite(dragged);
		return;
	}

	sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
	sf::Sprite* menuSprites[] = { startButton, optionsButton, quitButton, };
	
	for (sf::Sprite* s : menuSprites) 
	{
		s->setColor(isClicked(s, mouse) ? sf::Color(190, 190, 190) : sf::Color::White);
	}
}

void Game::render()
{
	window.draw(*background);
	
	if (state == PLAYING || state == PAUSED)
	{
		window.draw(*character);
		window.draw(*passport);

		if (!buttonClicked)
		{
			window.draw(*acceptButton);
			window.draw(*rejectButton);
		}
		else 
		{
			window.draw(animalAccepted ? *acceptStamp : *rejectStamp);
		}
	}
	if (state == PAUSED)
	{
		sf::RectangleShape overlay(sf::Vector2f(window.getSize()));
		overlay.setFillColor(sf::Color(0, 0, 0, 160));
		window.draw(overlay);
	}
	if (state == MENU || state == PAUSED) 
	{
		window.draw(*titleText);
		window.draw(*startButton);
		window.draw(*optionsButton);
		window.draw(*quitButton);
	}
	else if (state == SETTINGS)
	{
		window.draw(*titleText);
	}
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	if (event->button != sf::Mouse::Button::Left) 
	{
		return;
	}
	sf::Vector2f mouse = window.mapPixelToCoords(event->position);

	if (state == MENU)
	{
		if (isClicked(startButton, mouse))
		{
			startNewGame();
		}
		else if (isClicked(optionsButton, mouse))
		{
			setState(SETTINGS);
		}
		else if (isClicked(quitButton, mouse)) 
		{
			window.close();
		}
	}
	if (state == PAUSED)
	{
		if (isClicked(startButton, mouse))
		{
			setState(PLAYING);
		}
		else if (isClicked(optionsButton, mouse))
		{
			setState(SETTINGS);
		}
		else if (isClicked(quitButton, mouse)) 
		{
			window.close();
		}
	}
	if (state == SETTINGS) 
	{
		return;
	}

	if (!buttonClicked && acceptButton->getGlobalBounds().contains(mouse))
	{
		buttonClicked = true;
		animalAccepted = true;
	}
	if (!buttonClicked && rejectButton->getGlobalBounds().contains(mouse))
	{
		buttonClicked = true;
		animalAccepted = false;
	}
	if (passport->getGlobalBounds().contains(mouse))
	{
		dragged = passport;
		dragOffset = passport->getPosition() - mouse;
	}
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	if (event->button == sf::Mouse::Button::Left)
	{
		if (dragged == passport && buttonClicked && passport->getGlobalBounds().findIntersection(character->getGlobalBounds()))
		{
			if (animalAccepted == shouldAccept)
			{
				score += 30;
			}
			else 
			{
				score  -= 20;
			}
			std::cout << score;
			newCustomer();
		}
		dragged = nullptr;
	}
}


void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	if (event->scancode == sf::Keyboard::Scancode::Escape)
	{
		if (state == PLAYING)
		{
			setState(PAUSED);
		}
		else if (state == PAUSED)
		{
			setState(PLAYING);
		}
		else if (state == SETTINGS)
		{
			setState(previousState);
		}
	}
	
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
	   newCustomer();
	}

}


void Game::keyReleased(const sf::Event::KeyReleased* event)
{
}

void Game::newCustomer()
{
	dragged = nullptr;
	buttonClicked = false;
	
	int animalIndex = rand() % 3;
	int passportIndex = rand() % 3;

	if (animalIndex == passportIndex)
	{
		shouldAccept = true;
	}
	else {
		shouldAccept = false;
	}

	character->setTexture(animals[animalIndex], true);
	passport->setTexture(passports[passportIndex], true);

	character->setScale({ 1.0,1.0 });
	character->setPosition(sf::Vector2f(window.getSize().x / 12, window.getSize().y / 12));
	passport->setScale({ 0.6,0.6 });
	passport->setPosition(sf::Vector2f(window.getSize().x / 2, window.getSize().y / 3));
	acceptButton->setScale({ 0.6,0.6 });
	acceptButton->setPosition(sf::Vector2f(window.getSize().x / 1.25, window.getSize().y / 2));
	rejectButton->setScale({ 0.6,0.6 });
	rejectButton->setPosition(sf::Vector2f(window.getSize().x / 1.25, window.getSize().y / 1.65));
	acceptStamp->setScale({ 0.6,0.6 });
	rejectStamp->setScale({ 0.6,0.6 });
	

}
void Game::dragSprite(sf::Sprite* sprite)
{
	if (sprite != nullptr)
	{
		sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		sprite->setPosition(mouse + dragOffset);
	}
	sf::Vector2f stampPosition = passport->getPosition() + stampOffset;
	acceptStamp->setPosition(stampPosition);
	rejectStamp->setPosition(stampPosition);
}

void Game::centreSprites(sf::Sprite* sprite, float row)
{
	sf::FloatRect b = sprite->getLocalBounds();
	sprite->setOrigin(b.size / 2.f);
	float spacing = startButton->getGlobalBounds().size.y * 0.7f;
	sprite->setPosition({ window.getSize().x / 2.f, window.getSize().y / 2.f + row * spacing });
}

void Game::centreText(sf::Text* text, sf::Vector2f position)
{
	sf::FloatRect b = text->getLocalBounds();
	text->setOrigin(b.position + b.size / 2.f);
	text->setPosition(position);
}

bool Game::isClicked(sf::Sprite* sprite, sf::Vector2f mouse) 
{
	return sprite->getGlobalBounds().contains(mouse);
}

void Game::setState(GameState newState)
{
	if (newState == SETTINGS) 
	{
		previousState = state;
	}
	state = newState;

	switch (state) 
	{
	case MENU:
		titleText->setString("Critters Crossing");
		centreSprites(startButton, -1);
		centreSprites(optionsButton, 0);
		centreSprites(quitButton, 1);
		break;
	case PAUSED:
		titleText->setString("Paused");
		centreSprites(startButton, -1);
		centreSprites(optionsButton, 0);
		centreSprites(quitButton, 1);
		break;
	case SETTINGS:
		titleText->setString("Settings");
		centreSprites(startButton, 0);
		centreSprites(optionsButton, 0);
		break;
	default:
		break;
	}
	centreText(titleText, { window.getSize().x / 2.f, window.getSize().y / 2.f - 300.f });
}

void Game::startNewGame()
{
	score = 0;
	newCustomer();
	setState(PLAYING);
}

