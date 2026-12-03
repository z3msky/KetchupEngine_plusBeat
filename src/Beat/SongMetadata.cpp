#include "SongMetadata.h"

#include <iostream>
#include <fstream>

#include "Texture.h"
#include "Image.h"
#include "KSprite.h"

SongMetadata::SongMetadata(std::string mapName)
	: m_mapName(mapName), p_coverSprite(nullptr)
{
	ReadData();
}

SongMetadata::~SongMetadata()
{
	delete p_coverTex;
	delete p_coverImage;
	delete p_coverSprite;
}

void SongMetadata::ReadData()
{
	Trace::out("\t-----\n\tReading metadata for : %s\n", m_mapName.c_str());

	std::fstream metaFile;
	metaFile.open("Maps/" + m_mapName + "/meta.txt", std::ios::in);

	assert("Couldn't read map metadata" && metaFile.is_open());

	std::string currLine;
	int colonInd;
	std::string tag;
	std::string val;
	while (std::getline(metaFile, currLine, '\n')) {
		Trace::out("\t%s\n", currLine.c_str());
		
		// parse line
		colonInd = currLine.find(':');
		if (colonInd == std::string::npos)
			assert("Incorrectly formatted meta line" && false);
		tag = currLine.substr(0, colonInd);
		val = currLine.substr(colonInd + 1, currLine.size());

		if (tag == "TITLE")
		{
			m_title = val;
		}
		else if (tag == "ARTIST")
		{
			m_artist = val;
		}
		else if (tag == "CHART")
		{
			m_chartCreator = val;
		}
		else
		{
			assert("Incorrectly formatted meta line" && false);
		}
		
	}

	metaFile.close();

	Trace::out("\tDone...\n\t-----\n");

	// create cover sprite
	std::string texPath = "Maps/" + m_mapName + "/cover.tga";
	p_coverTex = new Texture(texPath.c_str());
	p_coverImage = new Image(p_coverTex, new Rect(0.0f, 0.0f, (float)p_coverTex->getWidth(), (float)p_coverTex->getHeight()));
	p_coverSprite = new KSprite(p_coverImage);
}

std::string SongMetadata::GetTitle()
{
	return m_title;
}

std::string SongMetadata::GetArtist()
{
	return m_artist;
}

std::string SongMetadata::GetChartCreator()
{
	return m_chartCreator;
}

KSprite* SongMetadata::GetCover()
{
	return p_coverSprite;
}
