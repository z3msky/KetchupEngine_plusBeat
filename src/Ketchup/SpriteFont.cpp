#include "SpriteFont.h"

#include <xmllite.h>
#include <shlwapi.h>

#include "Texture.h"
#include "KSprite.h"
#include "ImageManager.h"

//*********************************************************
// Don't forget to add the associated libs to your project 
// Properties/Linker/Input  -> add these
//		xmllite.lib
//		shlwapi.lib
//*********************************************************

SpriteFont::SpriteFont(std::string name)
{
	// Load texture
	std::string texPath = "Fonts/" +  name + ".tga";
	p_tex = new Texture(texPath.c_str());

	// Set name
	m_name = name;

	// Parse associated XML file
	XMLtoCollection("Fonts/" + name + ".xml");
}

SpriteFont::~SpriteFont()
{
	delete p_tex;
	for each (std::pair<Key, Glyph*> p in m_fontmap)
	{
		delete p.second;
	}
}

void SpriteFont::XMLtoCollection(std::string filename)
{
	HRESULT hr = S_OK;

	IXmlReader* reader = nullptr;
	IStream* readStream = nullptr;
	XmlNodeType nodeType;

	hr = CreateXmlReader(IID_PPV_ARGS(&reader), nullptr);
	assert(hr == S_OK && "Can't create XMLReader");

	hr = SHCreateStreamOnFile(filename.c_str(), STGM_READ, &readStream);
	assert(hr == S_OK && "Can't open file");

	reader->SetProperty(XmlReaderProperty_DtdProcessing, DtdProcessing_Prohibit);
	reader->SetInput(readStream);

	const wchar_t* stringValue = nullptr;
	unsigned int stringSize = 0;

	int key = 0;	// ASCII value
	int x = 0;		// x, y position of the glyph in texture
	int y = 0;
	int w = 0;		// width and height of the gluth in texture
	int h = 0;

	while (S_OK == reader->Read(&nodeType))
	{
		switch (nodeType)
		{
		case XmlNodeType::XmlNodeType_Element:
		{
			reader->GetQualifiedName(&stringValue, &stringSize);

			if (wcscmp(stringValue, L"character") == 0)
			{
				//Gets ASCII value
				reader->MoveToAttributeByName(L"key", nullptr);
				reader->GetValue(&stringValue, &stringSize);
				key = _wtoi(stringValue);
			}
			else if (wcscmp(stringValue, L"x") == 0)
			{
				ElementTextToInt(reader, x);
			}
			else if (wcscmp(stringValue, L"y") == 0)
			{
				ElementTextToInt(reader, y);
			}
			else if (wcscmp(stringValue, L"width") == 0)
			{
				ElementTextToInt(reader, w);
			}
			else if (wcscmp(stringValue, L"height") == 0)
			{
				ElementTextToInt(reader, h);
			}
			else
			{
			}
		} break;

		case XmlNodeType::XmlNodeType_EndElement:
		{
			reader->GetQualifiedName(&stringValue, &stringSize);
			assert(stringValue);

			//If we are at the end of "character", we found everything we need for this char
			if (wcscmp(stringValue, L"character") == 0)
			{
				//************************************************************************
				// You now have all the data for a character: key, x, y, w, h
				//
				// Load the associated image in the ImageManager 
				// (its name could be <font name><key> to insure uniqueness)
				//
				// Create the glyph and add it to the m_fontmap
				// NB: Consider moving the glyph's origin to the *upper-left* corner...
				//*************************************************************************
				
				std::string glyphName = m_name + "_" + std::to_string(key);

				// create glyph
				ImageManager::Load(glyphName, p_tex, x, y, w, h);
				Glyph* glyph = new KSprite(ImageManager::Get(glyphName));
				glyph->SetPivot(0, 0);
				glyph->SetPos(50, 50);

				// add to map
				m_fontmap.insert({key, glyph});
				
			}

		} break;

		//Don't care about these
		case XmlNodeType::XmlNodeType_Attribute:
		case XmlNodeType::XmlNodeType_CDATA:
		case XmlNodeType::XmlNodeType_Comment:
		case XmlNodeType::XmlNodeType_DocumentType:
		case XmlNodeType::XmlNodeType_None:
		case XmlNodeType::XmlNodeType_ProcessingInstruction:
		case XmlNodeType::XmlNodeType_Text:
		case XmlNodeType::XmlNodeType_Whitespace:
		case XmlNodeType::_XmlNodeType_Last:
		default:
		{} break;
		}
	}

	//Release COM objects
	if (readStream)
	{
		readStream->Release();
	}

	if (reader)
	{
		reader->Release();
	}
}

void SpriteFont::ElementTextToInt(IXmlReader* pReader, int& out)
{
	const wchar_t* stringValue = nullptr;
	UINT stringSize = 0;
	XmlNodeType nodeType;

	while (S_OK == pReader->Read(&nodeType))
	{
		if (nodeType == XmlNodeType::XmlNodeType_Text)
		{
			pReader->GetValue(&stringValue, &stringSize);
			assert(stringValue);

			out = _wtoi(stringValue);
			break;
		}
	}
}

SpriteFont::Glyph* SpriteFont::GetGlyph(char c)
{
	if (c == '\n') return nullptr;

	auto iter = m_fontmap.find((int)c);

	if (iter == m_fontmap.end()) iter = m_fontmap.find((int)'@');

	return iter->second;
}


