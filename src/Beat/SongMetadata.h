#ifndef SongMetadata_H
#define SongMetadata_H

#include <string>

class Texture;
class Image;
class KSprite;

class SongMetadata
{
public:

	SongMetadata() = delete;
	SongMetadata(std::string mapName);
	SongMetadata(const SongMetadata&) = delete;
	SongMetadata& operator = (const SongMetadata&) = delete;
	~SongMetadata();

	std::string GetTitle();
	std::string GetArtist();
	std::string GetChartCreator();

	KSprite* GetCover();

private:

	void ReadData();

	std::string m_mapName;

	std::string m_title;
	std::string m_artist;
	std::string m_chartCreator;

	Texture* p_coverTex;
	Image* p_coverImage;
	KSprite* p_coverSprite;
};

#endif