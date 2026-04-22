#pragma once
#include"Entity.h"
#include<vector>
#include<map>
#include<iostream>
#include<memory>

typedef std::vector<std::shared_ptr<Entity>> entityVector;
typedef std::map<std::string, entityVector> entityMap;

class EntityManager
{
	entityVector m_entities;
	entityMap m_entityMap;
	entityVector m_toAdd;
	size_t m_totalEntities = 0;

public:
	EntityManager();
	std::shared_ptr<Entity> addEntity(const std::string&);
	entityVector& getEntities();
	entityVector& getEntities(const std::string&);
	void removeDeadEntities(entityVector&);
	void update();
};