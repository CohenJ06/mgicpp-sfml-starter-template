
#include "Game.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

namespace
{
	const sf::Vector2f accessoryAnchor[3][3] =
	{
	{ {0.5f, 0.03f}, {0.5f, 0.37f}, {0.5f, 0.56f} }, 
	{ {0.5f, 0.18f}, {0.5f, 0.45f}, {0.5f, 0.62f} },   
	{ {0.5f, 0.04f}, {0.5f, 0.42f}, {0.5f, 0.62f} } 
	};
	const float accessorySize[3][3] =
	{
		{ 0.55f, 0.50f, 0.30f },  
		{ 0.40f, 0.40f, 0.20f },  
		{ 0.60f, 0.62f, 0.32f }   
	};

	const float passportIconHeight = 70.f;
	const int accessoryChance = 40;
}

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
	delete scoreText;
	delete livesText;
	delete timerText;
	for (int i = 0; i < ACCESSORY_COUNT; i++)
	{
		delete accessories[i];
		delete passportIcons[i];
	}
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
	accessoryTextures[HAT].loadFromFile("../Data/Images/My_art/Straw_Hat.png");
	accessoryTextures[GLASSES].loadFromFile("../Data/Images/My_art/glasses.png");
	accessoryTextures[MUSTACHE].loadFromFile("../Data/Images/My_art/mustache.png");
	font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf");

	titleText = new sf::Text(font, "", 64);
	scoreText = new sf::Text(font, "", 32);
	livesText = new sf::Text(font, "", 32);
	timerText = new sf::Text(font, "", 28);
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

	for (int i = 0; i < ACCESSORY_COUNT; i++)
	{
		accessories[i] = new sf::Sprite(accessoryTextures[i]);
		accessories[i]->setOrigin(accessories[i]->getLocalBounds().size / 2.f);

		passportIcons[i] = new sf::Sprite(accessoryTextures[i]);
		float iconScale = passportIconHeight / passportIcons[i]->getLocalBounds().size.y;
		passportIcons[i]->setScale({ iconScale,iconScale });
		passportIcons[i]->setOrigin(passportIcons[i]->getLocalBounds().size / 2.f);
	}

	startButton->setScale({ 5,5 });
	optionsButton->setScale({ 5,5 });
	quitButton->setScale({ 5,5 });

	scoreText->setPosition({ 20.f, 10.f });
	livesText->setPosition({ window.getSize().x - 200.f, 10.f });
	timerText->setPosition({ 20.f, window.getSize().y - 75.f });

	newCustomer();
	setState(MENU);
    return true;
}

void Game::update(float dt)
{
	updateHud();

	if (state == PLAYING) {
		dragSprite(dragged);
		updateTimer(dt);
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
		for (int i = 0; i < ACCESSORY_COUNT; i++)
		{
			if (animalHas[i])
			{
				window.draw(*accessories[i]);
			}
		}
		window.draw(*passport);

		for (int i = 0; i < ACCESSORY_COUNT; i++)
		{
			if (passportHas[i])
			{
				window.draw(*passportIcons[i]);
			}
		}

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
	if (state == PLAYING || state == PAUSED || state == LOSE)
	{
		window.draw(*scoreText);
		window.draw(*livesText);
	}
	if (state == PLAYING || state == PAUSED)
	{
		float fraction = timeLeft / customerTime;
		if (fraction < 0.f)
		{
			fraction = 0.f;
		}
		sf::RectangleShape timeBar(sf::Vector2f(400.f * fraction, 20.f));
		timeBar.setPosition({ 20.f, window.getSize().y - 35.f });
		timeBar.setFillColor(timeLeft < 3.f ? sf::Color(220, 50, 50) : sf::Color(80, 200, 90));
		window.draw(*timerText);
		window.draw(timeBar);
	}

	if (state == PAUSED || state == LOSE)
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
	else if (state == LOSE)
	{
		window.draw(*titleText);
		window.draw(*startButton);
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
		return;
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
		return;
	}
	if (state == LOSE)
	{
		if (isClicked(startButton, mouse))
		{
			startNewGame();
		}
		else if (isClicked(quitButton, mouse))
		{
			window.close();
		}
		return;
	}
	if (state != PLAYING) 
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
		if (state == PLAYING && dragged == passport && buttonClicked && passport->getGlobalBounds().findIntersection(character->getGlobalBounds()))
		{
			if (animalAccepted == shouldAccept)
			{
				score += 30;
			}
			else 
			{
				score  -= 20;
				RegisterMistake();
			}
			std::cout << score;
			if (state == PLAYING)
			{
				newCustomer();
			}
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
	timeLeft = customerTime;

	bool valid = (rand() % 2 == 0);
	currentAnimal = rand() % 3;
	int passportIndex = currentAnimal;

	for (int i = 0; i < ACCESSORY_COUNT; i++)
	{
		animalHas[i] = (rand() % 100) < accessoryChance;
		passportHas[i] = animalHas[i];
	}
	if (!valid)
	{
		int fault = rand() % (ACCESSORY_COUNT + 1);
		if (fault == ACCESSORY_COUNT)
		{
			passportIndex = (currentAnimal + 1 + rand() % 2) % 3;
		}
		else {
			passportHas[fault] = !passportHas[fault];
		}
	}

	shouldAccept = valid;

	character->setTexture(animals[currentAnimal], true);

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
	
	placeAccessories();
	updatePassPortIcons();
}


void Game::placeAccessories()
{
	sf::FloatRect b = character->getGlobalBounds();
	for (int i = 0; i < ACCESSORY_COUNT; i++)
	{
		float s = b.size.x * accessorySize[currentAnimal][i] / accessoryTextures[i].getSize().x;
		accessories[i]->setScale({ s,s });
		sf::Vector2f anchor = accessoryAnchor[currentAnimal][i];
		accessories[i]->setPosition({ b.position.x + b.size.x * anchor.x, b.position.y + b.size.y * anchor.y });
	}
}

void Game::updatePassPortIcons()
{
	sf::FloatRect b = passport->getGlobalBounds();
	float x = b.position.x + b.size.x * 0.1f;
	float y = b.position.y + b.size.y * 0.75f;

	for (int i = 0; i < ACCESSORY_COUNT; i++)
	{
		if (passportHas[i])
		{
			passportIcons[i]->setPosition({ x,y });
			x += passportIcons[i]->getGlobalBounds().size.x + 10.f;
		}
	}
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
	updatePassPortIcons();
}

void Game::updateTimer(float dt)
{
	timeLeft -= dt;
	if (timeLeft <= 0.f)
	{
		RegisterMistake();
		if (state == PLAYING)
		{
			newCustomer();
		}
	}
}
void Game::RegisterMistake()
{
	lives--;
	if (lives <= 0)
	{
		lives = 0;
		setState(LOSE);
	}
}

void Game::updateHud()
{
	scoreText->setString("Score: " + std::to_string(score));
	livesText->setString("Lives: " + std::to_string(lives));

	float shown = timeLeft > 0.f ? timeLeft : 0.f;
	std::string t = std::to_string(shown);
	timerText->setString("Time: " + t.substr(0, t.find('.') + 2));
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
	case LOSE:
		titleText->setString("Game Over \n Score: " + std::to_string(score));
		centreSprites(startButton, -1);
		centreSprites(quitButton, 0);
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
	lives = maxLives;
	newCustomer();
	setState(PLAYING);
}

