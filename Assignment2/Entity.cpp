#include"Entity.h"

Entity::Entity(size_t id, const std::string& tag)
	: m_id(id)
	, m_tag(tag)
{}

bool Entity::isActive() const
{
	return m_active;
}
const std::string& Entity::tag() const
{
	return m_tag;
}
const size_t Entity::id() const
{
	return m_id;
}
void Entity::destroy()
{
	m_active = false;
}

//bool Entity::collisionIndicatorX(const Vec2& xLimit) const
//{
//	return cTransform->position.x <= xLimit.x || cTransform->position.x >= xLimit.y;
//}
//
//bool Entity::collisionIndicatorY(const Vec2& yLimit) const
//{
//	return cTransform->position.y <= yLimit.x || cTransform->position.y >=yLimit.y;
//}

bool Entity::collisionIndicatorXLeft(float leftLimit) const
{
	return cTransform->position.x <= leftLimit;
}
bool Entity::collisionIndicatorXRight(float rightLimit) const
{
	return cTransform->position.x >= rightLimit;
}
bool Entity::collisionIndicatorYTop(float topLimit) const
{
	return cTransform->position.y <= topLimit;
}
bool Entity::collisionIndicatorYBottom(float bottomLimit) const
{
	return cTransform->position.y >= bottomLimit;
}

bool Entity::collisionIndicatorWithAnotherEntity(const Entity& e) const
{
	return Vec2(cTransform->position).dist(e.cTransform->position) <= (cCollision->radius + e.cCollision->radius);
}