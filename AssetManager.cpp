#include "AssetManager.hpp"
#include "DEFINITIONS.hpp"

void AssetManager::LoadTexture(string _name, string _fileName)
{
	Texture _tex;

	if (_tex.loadFromFile(_fileName))
		textures[_name] = _tex;
}

Texture& AssetManager::GetTexture(string _name)
{
	return textures.at(_name);
}

Texture& AssetManager::LoadAndGetTexture(string _name, string _fileName)
{
	LoadTexture(_name, _fileName);
	return GetTexture(_name);
}

void AssetManager::LoadFont(string _name, string _fileName)
{
	Font _font;

	if (_font.loadFromFile(_fileName))
		fonts[_name] = _font;
}

Font& AssetManager::GetFont(string _name)
{
	return fonts.at(_name);
}

Font& AssetManager::LoadAndGetFont(string _name, string _fileName)
{
	LoadFont(_name, _fileName);
	return GetFont(_name);
}

Music& AssetManager::PlayMusic(string _fileName, float _volume, bool _loop)
{
	Music _music;

	if (_music.openFromFile(_fileName))
	{
		_music.setVolume(_volume);
		_music.play();
		_music.setLoop(_loop);
	}

	return _music;
}

Card AssetManager::RandomCard()
{
	string _colors[4] = { SPADE_CARD, HEART_CARD, CLOVER_CARD, DIAMOND_CARD };
	string _value[13] = { ACE_CARD, TWO_CARD, THREE_CARD, FOUR_CARD, FIVE_CARD, SIX_CARD, SEVEN_CARD, EIGHT_CARD, NINE_CARD, TEN_CARD, JACK_CARD, QUEEN_CARD, KING_CARD };
	return Card(_colors[rand() % 4], _value[rand() % 13]);
}