#include"EntityManager.h"

EntityManager::EntityManager(){}

std::shared_ptr<Entity> EntityManager::addEntity(const std::string& tag)
{
	std::shared_ptr<Entity> newEntity(new Entity(++m_totalEntities, tag));
	m_toAdd.push_back(newEntity);
	return newEntity;
}

entityVector& EntityManager::getEntities()
{
	return m_entities;
}

entityVector& EntityManager::getEntities(const std::string& tag)
{
	return m_entityMap[tag];
}

void EntityManager::update()
{
	for (auto e : m_toAdd)
	{
		m_entities.push_back(e);
		m_entityMap[e->tag()].push_back(e);
	}
	m_toAdd.clear();
	removeDeadEntities(m_entities);
	/*for (auto& [tag, entityVec] : m_entityMap)
	{
		removeDeadEntities(entityVec);
	}*/
	for (auto& pair : m_entityMap)
	{
		auto& tag = pair.first;
		auto& entityVec = pair.second;

		removeDeadEntities(entityVec);
	}
}

void EntityManager::removeDeadEntities(entityVector& vec)
{
	vec.erase(std::remove_if(vec.begin(), vec.end(), [](std::shared_ptr<Entity> e) {return !e->isActive(); }), vec.end());
}