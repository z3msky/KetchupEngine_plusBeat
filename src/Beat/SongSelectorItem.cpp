#include "SongSelectorItem.h"

#include "MusicScene.h"
#include "SceneManager.h"
#include "SongMetadata.h"
#include "MetaDisplay.h"

SongSelectorItem::SongSelectorItem(MetaDisplay* metadataPane, std::string title)
	: SelectorListItem(title), p_metaDisplay(metadataPane)
{
	p_meta = new SongMetadata(title);
}

SongSelectorItem::~SongSelectorItem()
{
	delete p_meta;
}

void SongSelectorItem::OnSelect()
{
	if (p_metaDisplay) p_metaDisplay->SetSong(p_meta);
}

void SongSelectorItem::Execute()
{
	Scene* nextScene = new MusicScene(m_text);
	SceneManager::SetNextScene(nextScene);
}