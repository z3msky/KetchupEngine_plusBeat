#ifndef SongSelectorItem_H
#define SongSelectorItem_H

#include <list>
#include <string>

#include "SelectorListItem.h"

class MetaDisplay;
class SongMetadata;

class SongSelectorItem : public SelectorListItem
{
public:

	SongSelectorItem(MetaDisplay* metadataPane, std::string title);
	SongSelectorItem(const SongSelectorItem&) = delete;
	SongSelectorItem& operator = (const SongSelectorItem&) = delete;
	~SongSelectorItem();

	void OnSelect() override;
	void Execute() override;

private:

	MetaDisplay* p_metaDisplay;
	SongMetadata* p_meta;

};

#endif