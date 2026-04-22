//#include"header.h"
#include<iostream>
#include"Vec2.h"
#include"Game.h"

int main(int argc, char* argv[])
{
	/*Vec2 vec1;
	Vec2 vec2(0.5, 5);

	std::cout << vec1.x << ", " << vec2.y << std::endl;
	Vec2 vec3(0.5, 5);
	Vec2 vec4 = vec2 + vec3;
	std::cout << vec4.x << ", " << vec4.y << std::endl;
	Vec2 vec5(vec4);
	std::cout << vec5.x << ", " << vec5.y << std::endl;
	Vec2 vec6;
	vec6 += vec2;
	vec6 /= 50;
	vec6.x = 3;
	vec6.y = 4;
	std::cout << vec6.x << ", " << vec6.y << std::endl;
	std::cout << vec6.dist(vec1) << std::endl;*/

	/*Game game("config.txt");
	std::cout << game.m_windowConfig.W << " " << game.m_windowConfig.FS << std::endl;
	std::cout << game.m_bulletConfig.S << std::endl;*/

	Game game("config.txt");
	game.run();

	return 0;
}