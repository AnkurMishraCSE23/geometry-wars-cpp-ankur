#pragma once

#include<SFML/Graphics.hpp>
#include"EntityManager.h"
#include"Entity.h"
#include"Vec2.h"

struct WindowConfig { int W, H, FL, FS;  };
struct PlayerConfig { int SR, CR, FR, FG, FB, OR, OG, OB, OT, V; float S; };
struct EnemyConfig { int SR, CR, OR, OG, OB, OT, VMIN, VMAX, L, SI; float SMIN, SMAX; };
struct BulletConfig { int SR, CR, FR, FG, FB, OR, OG, OB, OT, V, L; float S; };

class Game
{
	sf::RenderWindow m_window;
	EntityManager m_entities;
	sf::Font m_font;
	sf::Text m_text;
	WindowConfig m_windowConfig;
	PlayerConfig m_playerConfig;
	EnemyConfig m_enemyConfig;
	BulletConfig m_bulletConfig;
	int m_score = 0;
	int m_currentFrame = 0;
	int m_lastEnemySpawnTime = 0;
	bool m_paused = false;
	bool m_running = true;
	//std::string m_newEntityName;

	std::shared_ptr<Entity> m_player;

	void init(const std::string&);
	void setResetPaused();

	void sMovement();
	void sUserInput();
	void sLifespan();
	void sRender();
	void sEnemySpawner();
	void sCollision();
	void sUpdateScore();

	void spawnPlayer();
	void spawnEnemy();
	void spawnSmallEnemies(std::shared_ptr<Entity>, bool);
	void spawnBullet(std::shared_ptr<Entity>, const Vec2&);
	void spawnSpecialWeapon(std::shared_ptr<Entity>);
	void spawnSmallPlayers();
	void spawnScore();
	void updateScore(int);

public:
	Game(const std::string&);
	void run();
};