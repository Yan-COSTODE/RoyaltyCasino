#pragma once

#include <map>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Card.hpp"

using namespace std;
using namespace sf;

class AssetManager
{
private:
	map<string, Texture> textures;
	map<string, Font> fonts;

public:
	AssetManager() {}
	~AssetManager() {}

	void LoadTexture(string _name, string _fileName);
	Texture& GetTexture(string _name);
	Texture& LoadAndGetTexture(string _name, string _fileName);

	void LoadFont(string _name, string _fileName);
	Font& GetFont(string _name);
	Font& LoadAndGetFont(string _name, string _fileName);

	Music& PlayMusic(string _fileName, float _volume, bool _loop = false);

	Card RandomCard();
};