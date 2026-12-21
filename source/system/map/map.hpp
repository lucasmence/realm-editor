#include <SFML/Graphics.hpp>
#include <list>
#include "../library/json.hpp"

#pragma once

#ifndef MAP_HPP
#define MAP_HPP

enum class MapObjectType {motTerrain, motProp, motEnvironment, motUnit, motMerchant, motPortal, motItem};

static const int editorGridSize = 64;
static const int editorMapDefaultSize = 3008; // 47 * 64, first multiple of 64 above 3000

inline int editorRoundSizeToGrid(int value, int maxValue = 99999)
{
	int maxAligned = (maxValue / editorGridSize) * editorGridSize;
	if (maxAligned < editorGridSize)
		maxAligned = editorGridSize;
	if (value <= 0)
		return editorGridSize;
	int snapped = ((value + editorGridSize / 2) / editorGridSize) * editorGridSize;
	if (snapped < editorGridSize)
		snapped = editorGridSize;
	if (snapped > maxAligned)
		snapped = maxAligned;
	return snapped;
}

inline int editorRoundSizeUpToGrid(int value, int maxValue = 99999)
{
	int maxAligned = (maxValue / editorGridSize) * editorGridSize;
	if (maxAligned < editorGridSize)
		maxAligned = editorGridSize;
	if (value <= editorGridSize)
		return editorGridSize;
	int snapped = ((value + editorGridSize - 1) / editorGridSize) * editorGridSize;
	if (snapped > maxAligned)
		snapped = maxAligned;
	return snapped;
}

class Manager;
class Model;

struct MapObjectFieldString
{
	std::string value;
	bool active;
};

struct MapObjectFieldInt
{
	int value;
	bool active;
};

struct MapObjectFieldFloat
{
	float value;
	bool active;
};

struct MapObjectFieldBool
{
	bool value;
	bool active;
};

struct MapObjectField
{
	std::string field;
	MapObjectFieldString valueString = MapObjectFieldString{"", false};
	MapObjectFieldInt valueInt = MapObjectFieldInt{0, false};
	MapObjectFieldFloat valueFloat = MapObjectFieldFloat{0.f, false};
	MapObjectFieldBool valueBool = MapObjectFieldBool{false, false};
};

struct MapObject
{
	MapObjectType type;
	sf::Vector2f position;
	float angle;
};

struct MapObjectUnit : public MapObject
{
	std::shared_ptr<Model> model;
	std::list<MapObjectField> fields;
	MapObjectUnit(MapObjectType type, sf::Vector2f position, float angle, std::shared_ptr<Model> model, std::list<MapObjectField> fields) :
		MapObject{ type, position, angle}, model(model), fields(fields) {};
};

struct MapObjectMatrix : public MapObject
{
	sf::Vector2f positionEnd;
	std::list<std::shared_ptr<Model>> models;
};

struct MapData
{
	std::string name = "", version = "1.00", music = "none", musicNight = "", weatherName = "", particles = "none";
	float weatherChance = 0.f;
	sf::Vector2i size = sf::Vector2i(editorMapDefaultSize, editorMapDefaultSize);
	MapObjectUnit textureBackground = MapObjectUnit{ MapObjectType::motTerrain, sf::Vector2f(-200.f, -200.f), 0.f, nullptr, {} };

	std::list<std::string> terrainLayers;
};

class Map
{
	public:
		Manager* manager;
		std::list<MapObjectUnit> objects;
		MapData data;
		json file;
		std::string filename;
		bool dirty;

		Map(Manager* manager);
		~Map();

		bool addObjectUnit(MapObjectUnit object);
		bool removeObjectUnit(MapObjectUnit& object);
		bool moveObjectToFront(std::shared_ptr<Model> model);
		bool moveObjectToBack(std::shared_ptr<Model> model);
		bool clearObjects();
		std::string getTextureFromUnit(json line, MapObjectType type);
		std::string getOriginFromField(json line, MapObjectType type);
		std::list<MapObjectField> getSubfieldsFromLine(json line);
		bool updateMapInfo();
		int getObjectPriority(MapObjectType type);
		int getPortalTypePriority(std::string portalType);
		int getObjectAutoPriority(MapObjectType type);
		std::vector<std::string> getSubFieldsExceptionsList();

		std::string getTextureName(std::shared_ptr<Model> model);
		bool updateTerrainLayers();
		bool applyTerrainLayers();
		bool renderMap(bool showNotification = true);
		bool renderObject(json& localfile, MapObjectUnit& object);
		bool renderObjectField(json& localfile, MapObjectField& field);
		bool saveMap();
		bool saveMapAs();
		bool saveMapAfter();
		bool saveMapTemp();
		bool deleteMapTemp();
		bool loadMapTemp();
		bool loadMap(std::string file = "");
		bool loadMapAfter();
		bool newMap();
		bool reloadMap();
		std::string getTriggerTemplatePath();
		bool createTriggerFile();
		std::string getRelativePath(std::string path, std::string target);
};

#endif