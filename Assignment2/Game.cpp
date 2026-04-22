#include"Game.h"
#include<fstream>
#include<iostream>
#include<SFML/Graphics.hpp>
#include<random>

Game::Game(const std::string& config)
{
	init(config);
}

void Game::init(const std::string& path)
{
	std::ifstream fin(path);
	std::string name;
	/*int wWidth = 0, wHeight = 0, frameRateLimit = 0;*/
	while (fin >> name)
	{
		if (name == "Window")
		{
			fin >> m_windowConfig.W >> m_windowConfig.H >> m_windowConfig.FL >> m_windowConfig.FS;
		}
		else if (name == "Player")
		{
			fin >> m_playerConfig.SR >> m_playerConfig.CR >> m_playerConfig.S >> m_playerConfig.FR >> m_playerConfig.FG >> m_playerConfig.FB >> m_playerConfig.OR >> m_playerConfig.OG >> m_playerConfig.OB >> m_playerConfig.OT >> m_playerConfig.V;
		}
		else if (name == "Enemy")
		{
			fin >> m_enemyConfig.SR >> m_enemyConfig.CR >> m_enemyConfig.SMIN >> m_enemyConfig.SMAX >> m_enemyConfig.OR >> m_enemyConfig.OG >> m_enemyConfig.OB >> m_enemyConfig.OT >> m_enemyConfig.VMIN >> m_enemyConfig.VMAX >> m_enemyConfig.L >> m_enemyConfig.SI;
		}
		else if (name == "Bullet")
		{
			fin >> m_bulletConfig.SR >> m_bulletConfig.CR >> m_bulletConfig.S >> m_bulletConfig.FR >> m_bulletConfig.FG >> m_bulletConfig.FB >> m_bulletConfig.OR >> m_bulletConfig.OG >> m_bulletConfig.OB >> m_bulletConfig.OT >> m_bulletConfig.V >> m_bulletConfig.L;
		}
	}
	m_window.create(sf::VideoMode(m_windowConfig.W, m_windowConfig.H), "Assignment2");
	m_window.setFramerateLimit(m_windowConfig.FL);

	spawnPlayer();
	spawnScore();
}

void Game::run()
{
	while (m_running)
	{
		m_entities.update();
		sUserInput();

		if (!m_paused)
		{
			sEnemySpawner();
			sCollision();
			sUpdateScore();
			sLifespan();
			sMovement();
			//sUserInput();
		}

		//sEnemySpawner();
		//sMovement();
		//sCollision();
		//sUserInput();
		//std::cout << "hello";
		//spawnEnemy();
		sRender();


		m_currentFrame++;
	}
}

void Game::setResetPaused()
{
	m_paused = !m_paused;
}

void Game::spawnPlayer()
{
	auto entity = m_entities.addEntity("Player");
	float mx = m_window.getSize().x / 2.0f;
	float my = m_window.getSize().y / 2.0f;
	entity->cTransform = std::make_shared<CTransform>(Vec2(mx, my), Vec2(0.0f, 0.0f), 0.0f);
	entity->cShape = std::make_shared<CShape>(m_playerConfig.SR, m_playerConfig.V, sf::Color(m_playerConfig.FR, m_playerConfig.FG, m_playerConfig.FB), sf::Color(m_playerConfig.OR, m_playerConfig.OG, m_playerConfig.OB), m_playerConfig.OT);
	entity->cInput = std::make_shared<CInput>();
	entity->cCollision = std::make_shared<CCollision>(m_playerConfig.CR);
	entity->cScore = std::make_shared<CScore>(0);
	m_player = entity;
}

void Game::spawnEnemy()
{
	m_lastEnemySpawnTime = m_currentFrame;
	auto entity = m_entities.addEntity("Enemy");
	//float ex = rand() % m_window.getSize().x;
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> distX(m_enemyConfig.SR, m_window.getSize().x - m_enemyConfig.SR);
	std::uniform_int_distribution<> distY(m_enemyConfig.SR, m_window.getSize().y - m_enemyConfig.SR);
	float ex = distX(gen);
	float ey = distY(gen);
	std::uniform_real_distribution<float> distVX(-100.0f, 100.0f);
	std::uniform_real_distribution<float> distVY(-100.0f, 100.0f);
	float targetxTemp = distVX(gen);
	float targetyTemp = distVY(gen);
	//Vec2 vecTemp(targetxTemp, targetyTemp);
	float targetx = targetxTemp / Vec2(ex, ey).dist(Vec2(targetxTemp, targetyTemp));
	float targety = targetyTemp / Vec2(ex, ey).dist(Vec2(targetxTemp, targetyTemp));
	std::uniform_int_distribution<> distSpeed(m_enemyConfig.SMIN, m_enemyConfig.SMAX);
	float speed = distSpeed(gen);
	float vx = targetx * speed;
	float vy = targety * speed;
	entity->cTransform = std::make_shared<CTransform>(Vec2(ex, ey), Vec2(vx, vy), 0.0f);
	std::uniform_int_distribution<> distV(m_enemyConfig.VMIN, m_enemyConfig.VMAX);
	float v = distV(gen);
	std::uniform_int_distribution<> distFR(0, 255);
	std::uniform_int_distribution<> distFG(0, 255);
	std::uniform_int_distribution<> distFB(0, 255);
	float rFR = distFR(gen);
	float rFG = distFG(gen);
	float rFB = distFB(gen);
	entity->cShape = std::make_shared<CShape>(m_enemyConfig.SR, v, sf::Color(rFR, rFG, rFB), sf::Color(m_enemyConfig.OR, m_enemyConfig.OG, m_enemyConfig.OB), m_enemyConfig.OT);
	entity->cCollision = std::make_shared<CCollision>(m_enemyConfig.CR);
}

void Game::sRender()
{
	sf::Event event;
	while (m_window.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			//m_window.close();
			m_running = false;
		}
	}

	m_window.clear();
	m_player->cShape->circle.setPosition(m_player->cTransform->position.x, m_player->cTransform->position.y);
	m_player->cTransform->angle += 1.0f;
	m_player->cShape->circle.setRotation(m_player->cTransform->angle);
	m_window.draw(m_player->cShape->circle);
	for (auto& e : m_entities.getEntities())
	{
		e->cShape->circle.setPosition(e->cTransform->position.x, e->cTransform->position.y);
		e->cTransform->angle += 1.0f;
		e->cShape->circle.setRotation(e->cTransform->angle);
		if (e->tag() == "Bullet")
		{
			sf::Color fillColor = e->cShape->circle.getFillColor();
			fillColor.a -= static_cast<int>(255.0f / e->cLifespan->total);
			e->cShape->circle.setFillColor(fillColor);
			sf::Color outlineColor = e->cShape->circle.getOutlineColor();
			outlineColor.a -= static_cast<int>(255.0f / e->cLifespan->total);
			e->cShape->circle.setOutlineColor(outlineColor);
		}
		if (e->tag() == "SmallEnemy")
		{
			if (e->cCollisionWithBullet->val)
			{
				sf::Color fillColor = e->cShape->circle.getFillColor();
				sf::Color outlineColor = e->cShape->circle.getOutlineColor();
				if (fillColor.a < static_cast<int>(255.0f / e->cLifespan->total))
				{
					fillColor.a = 0;
					e->cShape->circle.setFillColor(fillColor);
				}
				else
				{
					fillColor.a -= static_cast<int>(255.0f / e->cLifespan->total);
					e->cShape->circle.setFillColor(fillColor);
				}
				if (outlineColor.a < static_cast<int>(255.0f / e->cLifespan->total))
				{
					outlineColor.a = 0;
					e->cShape->circle.setOutlineColor(outlineColor);
				}
				else
				{
					outlineColor.a -= static_cast<int>(255.0f / e->cLifespan->total);
					e->cShape->circle.setOutlineColor(outlineColor);
				}
				//fillColor.a -= static_cast<int>(255.0f / e->cLifespan->total);
				//e->cShape->circle.setFillColor(fillColor);
				//sf::Color outlineColor = e->cShape->circle.getOutlineColor();
				//outlineColor.a -= static_cast<int>(255.0f / e->cLifespan->total);
				//e->cShape->circle.setOutlineColor(outlineColor);
			}
		}
		if (e->tag() == "SmallPlayer")
		{
			sf::Color fillColor = e->cShape->circle.getFillColor();
			sf::Color outlineColor = e->cShape->circle.getOutlineColor();
			if (fillColor.a < static_cast<int>(255.0f / e->cLifespan->total))
			{
				fillColor.a = 0;
				e->cShape->circle.setFillColor(fillColor);
			}
			else
			{
				fillColor.a -= static_cast<int>(255.0f / e->cLifespan->total);
				e->cShape->circle.setFillColor(fillColor);
			}
			if (outlineColor.a < static_cast<int>(255.0f / e->cLifespan->total))
			{
				outlineColor.a = 0;
				e->cShape->circle.setOutlineColor(outlineColor);
			}
			else
			{
				outlineColor.a -= static_cast<int>(255.0f / e->cLifespan->total);
				e->cShape->circle.setOutlineColor(outlineColor);
			}
		}
		m_window.draw(e->cShape->circle);
	}
	m_window.draw(m_text);
	m_window.display();
}

void Game::sEnemySpawner()
{
	if (m_currentFrame - m_lastEnemySpawnTime >= m_enemyConfig.SI)
	{
		spawnEnemy();
	}
}

void Game::spawnBullet(std::shared_ptr<Entity> entity, const Vec2& target)
{
	auto bullet = m_entities.addEntity("Bullet");
	float dxTemp = target.x - entity->cTransform->position.x;
	float dyTemp = target.y - entity->cTransform->position.y;
	float dx = dxTemp / entity->cTransform->position.dist(target);
	float dy = dyTemp / entity->cTransform->position.dist(target);
	float vx = dx * m_bulletConfig.S;
	float vy = dy * m_bulletConfig.S;
	bullet->cTransform = std::make_shared<CTransform>(Vec2(m_player->cTransform->position.x, m_player->cTransform->position.y), Vec2(vx, vy), 0.0f);
	//bullet->cTransform = std::make_shared<CTransform>(Vec2(target), Vec2(0.0f, 0.0f), 0.0f);
	bullet->cShape = std::make_shared<CShape>(m_bulletConfig.SR, m_bulletConfig.V, sf::Color(m_bulletConfig.FR, m_bulletConfig.FG, m_bulletConfig.FB), sf::Color(m_bulletConfig.OR, m_bulletConfig.OG, m_bulletConfig.OB), m_bulletConfig.OT);
	bullet->cCollision = std::make_shared<CCollision>(m_bulletConfig.CR);
	bullet->cLifespan = std::make_shared<CLifespan>(m_bulletConfig.L);
}

void Game::sUserInput()
{
	//only set the bools in cInput here, don't implement the actual movement here;

	sf::Event event;
	while (m_window.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			//m_window.close();
			m_running = false;
		}
		if (event.type == sf::Event::KeyPressed)
		{
			switch (event.key.code)
			{
			case sf::Keyboard::W:
				std::cout << "W Key pressed" << std::endl;
				m_player->cInput->up = true;
				break;
			case sf::Keyboard::S:
				std::cout << "S Key pressed" << std::endl;
				m_player->cInput->down = true;
				break;
			case sf::Keyboard::D:
				std::cout << "D Key pressed" << std::endl;
				m_player->cInput->right = true;
				break;
			case sf::Keyboard::A:
				std::cout << "A Key pressed" << std::endl;
				m_player->cInput->left = true;
				break;
			case sf::Keyboard::Space:
				std::cout << "Space Key pressed" << std::endl;
				m_player->cInput->shoot = true;
				spawnSpecialWeapon(m_player);
				break;
			case sf::Keyboard::P:
				std::cout << "Pause Key pressed" << std::endl;
				setResetPaused();
				break;
			}
		}
		if (event.type == sf::Event::KeyReleased)
		{
			switch (event.key.code)
			{
			case sf::Keyboard::W:
				std::cout << "W Key released" << std::endl;
				m_player->cInput->up = false;
				break;
			case sf::Keyboard::S:
				std::cout << "S Key released" << std::endl;
				m_player->cInput->down = false;
				break;
			case sf::Keyboard::D:
				std::cout << "D Key released" << std::endl;
				m_player->cInput->right = false;
				break;
			case sf::Keyboard::A:
				std::cout << "A Key released" << std::endl;
				m_player->cInput->left = false;
				break;
			/*case sf::Keyboard::Space:
				std::cout << "Space Key released" << std::endl;
				m_player->cInput->shoot = false;
				break;*/
			}
		}
		if (event.type == sf::Event::MouseButtonPressed)
		{
			if (event.mouseButton.button == sf::Mouse::Left)
			{
				std::cout << "Left mouse button clicked at (" << event.mouseButton.x << ", " << event.mouseButton.y << ")" << std::endl;
				spawnBullet(m_player, Vec2(event.mouseButton.x, event.mouseButton.y));
			}
		}
	}
}

void Game::sMovement()
{
	//player movement
	m_player->cTransform->velocity = { 0.0f, 0.0f };
	if (m_player->cInput->up)
	{
		m_player->cTransform->velocity.y = -1.0 * m_playerConfig.S;
	}
	if (m_player->cInput->down)
	{
		m_player->cTransform->velocity.y = m_playerConfig.S;
	}
	if (m_player->cInput->right)
	{
		m_player->cTransform->velocity.x = m_playerConfig.S;
	}
	if (m_player->cInput->left)
	{
		m_player->cTransform->velocity.x = -1.0 * m_playerConfig.S;
	}
	m_player->cTransform->position.x += m_player->cTransform->velocity.x;
	m_player->cTransform->position.y += m_player->cTransform->velocity.y;

	//bullet movement
	auto& bulletsActive = m_entities.getEntities("Bullet");
	for (auto& bullet : bulletsActive)
	{
		bullet->cTransform->position.x += bullet->cTransform->velocity.x;
		bullet->cTransform->position.y += bullet->cTransform->velocity.y;
	}

	//enemy movement
	auto& enemiesActive = m_entities.getEntities("Enemy");
	for (auto& enemy : enemiesActive)
	{
		enemy->cTransform->position.x += enemy->cTransform->velocity.x;
		enemy->cTransform->position.y += enemy->cTransform->velocity.y;
	}

	//small enemy movement
	auto& smallEnemiesActive = m_entities.getEntities("SmallEnemy");
	for (auto& smallEnemy : smallEnemiesActive)
	{
		smallEnemy->cTransform->position.x += smallEnemy->cTransform->velocity.x;
		smallEnemy->cTransform->position.y += smallEnemy->cTransform->velocity.y;
	}
	/*smallEnemiesActive = m_entities.getEntities("SmallEnemyBullet");
	for (auto& smallEnemy : smallEnemiesActive)
	{
		smallEnemy->cTransform->position.x += smallEnemy->cTransform->velocity.x;
		smallEnemy->cTransform->position.y += smallEnemy->cTransform->velocity.y;
	}*/

	//small player movement
	auto& smallPlayersActive = m_entities.getEntities("SmallPlayer");
	for (auto& smallPlayer : smallPlayersActive)
	{
		smallPlayer->cTransform->position += smallPlayer->cTransform->velocity;
	}
}

void Game::sCollision()
{
	if (m_player->collisionIndicatorXLeft(m_playerConfig.CR + m_playerConfig.OT))
	{
		m_player->cInput->left = false;
	}
	if (m_player->collisionIndicatorXRight(m_windowConfig.W - m_playerConfig.CR - m_playerConfig.OT))
	{
		m_player->cInput->right = false;
	}
	if (m_player->collisionIndicatorYTop(m_playerConfig.CR + m_playerConfig.OT))
	{
		m_player->cInput->up = false;
	}
	if (m_player->collisionIndicatorYBottom(m_windowConfig.H - m_playerConfig.CR - m_playerConfig.OT))
	{
		m_player->cInput->down = false;
	}

	for (auto& enemy : m_entities.getEntities("Enemy"))
	{
		if (enemy->collisionIndicatorXLeft(enemy->cCollision->radius + enemy->cShape->circle.getOutlineThickness()))
		{
			enemy->cTransform->velocity.x *= -1.0f;
		}
		if (enemy->collisionIndicatorXRight(m_windowConfig.W - enemy->cCollision->radius - enemy->cShape->circle.getOutlineThickness()))
		{
			enemy->cTransform->velocity.x *= -1.0f;
		}
		if (enemy->collisionIndicatorYTop(enemy->cCollision->radius + enemy->cShape->circle.getOutlineThickness()))
		{
			enemy->cTransform->velocity.y *= -1.0f;
		}
		if (enemy->collisionIndicatorYBottom(m_windowConfig.H - enemy->cCollision->radius - enemy->cShape->circle.getOutlineThickness()))
		{
			enemy->cTransform->velocity.y *= -1.0f;
		}
		if (enemy->collisionIndicatorWithAnotherEntity(*m_player))
		{
			enemy->destroy();
			std::cout << "Collision with player detected!" << std::endl;
			/*if (m_player->cScore->score < 50)
			{
				m_player->cScore->score = 0;
			}
			else
			{
				m_player->cScore->score -= 50;
			}*/
			updateScore(-50);
			std::cout << "Score: " << m_player->cScore->score << std::endl;
			spawnSmallEnemies(enemy, false);
		}
		for (auto& bullet : m_entities.getEntities("Bullet"))
		{
			if (enemy->collisionIndicatorWithAnotherEntity(*bullet))
			{
				enemy->destroy();
				bullet->destroy();
				std::cout << "Collision with bullet detected!" << std::endl;
				//m_player->cScore->score += 100;
				updateScore(100);
				std::cout << "Score: " << m_player->cScore->score << std::endl;
				spawnSmallEnemies(enemy, true);
				/*std::vector<std::shared_ptr<Entity>> smallEntityVector = spawnSmallEnemiesBullet(enemy);
				for (auto& e : smallEntityVector)
				{
					e->cLifespan = std::make_shared<CLifespan>(5);
				}*/
			}
		}
		for (auto& smallPlayer : m_entities.getEntities("SmallPlayer"))
		{
			if (enemy->collisionIndicatorWithAnotherEntity(*smallPlayer))
			{
				enemy->destroy();
				//bullet->destroy();
				std::cout << "Collision with small player detected!" << std::endl;
				updateScore(100);
				std::cout << "Score: " << m_player->cScore->score << std::endl;
				spawnSmallEnemies(enemy, true);
			}
		}
	}
	for (auto& enemy : m_entities.getEntities("SmallEnemy"))
	{
		if (enemy->cCollisionWithBullet->val)
		{
			continue;
		}
		if (enemy->collisionIndicatorXLeft(enemy->cCollision->radius + enemy->cShape->circle.getOutlineThickness()))
		{
			enemy->cTransform->velocity.x *= -1.0f;
		}
		if (enemy->collisionIndicatorXRight(m_windowConfig.W - enemy->cCollision->radius - enemy->cShape->circle.getOutlineThickness()))
		{
			enemy->cTransform->velocity.x *= -1.0f;
		}
		if (enemy->collisionIndicatorYTop(enemy->cCollision->radius + enemy->cShape->circle.getOutlineThickness()))
		{
			enemy->cTransform->velocity.y *= -1.0f;
		}
		if (enemy->collisionIndicatorYBottom(m_windowConfig.H - enemy->cCollision->radius - enemy->cShape->circle.getOutlineThickness()))
		{
			enemy->cTransform->velocity.y *= -1.0f;
		}
		if (enemy->collisionIndicatorWithAnotherEntity(*m_player))
		{
			enemy->destroy();
			std::cout << "Collision with player detected!" << std::endl;
			updateScore(-25);
			std::cout << "Score: " << m_player->cScore->score << std::endl;
			spawnSmallEnemies(enemy, true);
		}
		for (auto& bullet : m_entities.getEntities("Bullet"))
		{
			if (enemy->collisionIndicatorWithAnotherEntity(*bullet))
			{
				enemy->destroy();
				bullet->destroy();
				std::cout << "Collision with bullet detected!" << std::endl;
				updateScore(200);
				std::cout << "Score: " << m_player->cScore->score << std::endl;
				spawnSmallEnemies(enemy, true);
			}
		}
		for (auto& smallPlayer : m_entities.getEntities("SmallPlayer"))
		{
			if (enemy->collisionIndicatorWithAnotherEntity(*smallPlayer))
			{
				enemy->destroy();
				//bullet->destroy();
				std::cout << "Collision with small player detected!" << std::endl;
				updateScore(200);
				std::cout << "Score: " << m_player->cScore->score << std::endl;
				spawnSmallEnemies(enemy, true);
			}
		}
	}
}

void Game::spawnSmallEnemies(std::shared_ptr<Entity> entity, bool val)
{
	//std::vector<std::shared_ptr<Entity>> smallEntityVector;
	float angleStep = 360.0f / entity->cShape->circle.getPointCount();
	float angle = 0.0f;
	for (int i = 0; i < entity->cShape->circle.getPointCount(); i++)
	{
		float rad = angle * 3.14159f / 180.0f;
		auto smallEnemy = m_entities.addEntity("SmallEnemy");
		//smallEntityVector.push_back(smallEnemy);
		smallEnemy->cTransform = std::make_shared<CTransform>(entity->cTransform->position, Vec2(std::cos(rad) * 1.0f, std::sin(rad) * 1.0f), 0.0f);
		smallEnemy->cShape = std::make_shared<CShape>(entity->cShape->circle.getRadius()/2.0f, entity->cShape->circle.getPointCount(), sf::Color(entity->cShape->circle.getFillColor()), sf::Color(entity->cShape->circle.getOutlineColor()), entity->cShape->circle.getOutlineThickness() / 2.0f);
		//smallEnemy->cCollision = std::make_shared<CCollision>(entity->cShape->circle.getRadius() / 2.0f);
		//smallEnemy->cLifespan = std::make_shared<CLifespan>(5);
		smallEnemy->cCollisionWithBullet = std::make_shared<CCollisionWithBullet>(val);
		if (val)
		{
			smallEnemy->cLifespan = std::make_shared<CLifespan>(60);
		}
		else
		{
			smallEnemy->cCollision = std::make_shared<CCollision>(entity->cShape->circle.getRadius() / 2.0f);
		}
		angle += angleStep;
	}
	//return smallEntityVector;
}

//void Game::spawnSmallEnemiesPlayer(std::shared_ptr<Entity> entity)
//{
//	std::cout << entity->cShape->circle.getPointCount() << std::endl;
//	float angle = 0.0f;
//	for (int i = 0; i < entity->cShape->circle.getPointCount(); i++)
//	{
//		auto smallEnemy = m_entities.addEntity("SmallEnemyPlayer");
//		//smallEntityVector.push_back(smallEnemy);
//		smallEnemy->cTransform = std::make_shared<CTransform>(entity->cTransform->position, Vec2(5.0f, 0.0f), 0.0f);
//		smallEnemy->cShape = std::make_shared<CShape>(entity->cShape->circle.getRadius() / 2.0f, entity->cShape->circle.getPointCount(), sf::Color(entity->cShape->circle.getFillColor()), sf::Color(entity->cShape->circle.getOutlineColor()), entity->cShape->circle.getOutlineThickness() / 2.0f);
//		smallEnemy->cCollision = std::make_shared<CCollision>(entity->cShape->circle.getRadius() / 2.0f);
//	}
//}

void Game::sLifespan()
{
	for (auto& bullet : m_entities.getEntities("Bullet"))
	{
		if (bullet->cLifespan->remaining <= 0)
		{
			bullet->destroy();
			//break;
			continue;
		}
		bullet->cLifespan->remaining--;
	}
	for (auto& smallEnemy : m_entities.getEntities("SmallEnemy"))
	{
		if (!smallEnemy->cCollisionWithBullet->val)
		{
			continue;
		}
		if (smallEnemy->cLifespan->remaining <= 0)
		{
			smallEnemy->destroy();
			//break;
			continue;
		}
		smallEnemy->cLifespan->remaining--;
	}
	for (auto& smallPlayer : m_entities.getEntities("SmallPlayer"))
	{
		if (smallPlayer->cLifespan->remaining <= 0)
		{
			smallPlayer->destroy();
			continue;
		}
		smallPlayer->cLifespan->remaining--;
	}
}

void Game::updateScore(int diff)
{
	if (diff < 0)
	{
		if (m_player->cScore->score < -diff)
		{
			m_player->cScore->score = 0;
			return;
		}
	}
	
	m_player->cScore->score += diff;
}

void Game::spawnScore()
{
	//auto score = m_entities.addEntity("Score");
	//score->cShape = std::make_shared<CShape>();
	//score->cTransform = std::make_shared<CTransform>();
	//sf::Font font;
	if (!m_font.loadFromFile("Font_Orbitron.ttf"))
	{
		std::cout << "Font could not be loaded!" << std::endl;
		return;
	}
	//sf::Text score;
	m_text.setFont(m_font);
	m_text.setString("Score: 0");
	m_text.setCharacterSize(30);
	m_text.setFillColor(sf::Color::White);
	m_text.setPosition(5.0f, 5.0f);
}

void Game::sUpdateScore()
{
	m_score = m_player->cScore->score;
	m_text.setString("Score: " + std::to_string(m_score));
}

void Game::spawnSpecialWeapon(std::shared_ptr<Entity> entity)
{
	spawnSmallPlayers();
}

void Game::spawnSmallPlayers()
{
	float angleStep = 360.0f / m_player->cShape->circle.getPointCount();
	float angle = 0.0f;

	for (int i = 0; i < m_player->cShape->circle.getPointCount(); i++)
	{
		auto e = m_entities.addEntity("SmallPlayer");
		e->cShape = std::make_shared<CShape>(m_player->cShape->circle.getRadius() / 2.0f, m_player->cShape->circle.getPointCount(), m_player->cShape->circle.getFillColor(), m_player->cShape->circle.getOutlineColor(), m_player->cShape->circle.getOutlineThickness());
		auto rad = angle * 3.14159f / 180.0f;
		e->cTransform = std::make_shared<CTransform>(m_player->cTransform->position, Vec2(std::cos(rad) * 1.0f, std::sin(rad) * 1.0f), 0.0f);
		e->cCollision = std::make_shared<CCollision>(e->cShape->circle.getRadius());
		e->cLifespan = std::make_shared<CLifespan>(120);
		angle += angleStep;
	}
}