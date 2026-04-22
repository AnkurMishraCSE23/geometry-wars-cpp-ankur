#pragma once
#include"Components.h"
#include<memory>
#include<string>

class Entity
{
	friend class EntityManager;

	bool m_active = true;
	const size_t m_id = 0;
	const std::string m_tag = "default";

	//Entity();
	Entity(size_t, const std::string&);

public:
	std::shared_ptr<CTransform> cTransform;
	std::shared_ptr<CShape> cShape;
	std::shared_ptr<CCollision> cCollision;
	std::shared_ptr<CScore> cScore;
	std::shared_ptr<CLifespan> cLifespan;
	std::shared_ptr<CInput> cInput;
	std::shared_ptr<CCollisionWithBullet> cCollisionWithBullet;

	bool isActive() const;
	const std::string& tag() const;
	const size_t id() const;
	void destroy();
	bool collisionIndicatorXLeft(float) const;
	bool collisionIndicatorXRight(float) const;
	bool collisionIndicatorYTop(float) const;
	bool collisionIndicatorYBottom(float) const;
	bool collisionIndicatorWithAnotherEntity(const Entity&) const;
};