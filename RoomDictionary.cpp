#include "RoomDictionary.h"

RoomDictionary::RoomDictionary(std::size_t bucketCount) : buckets_(bucketCount)
{
	
}

std::size_t RoomDictionary::indexFor(unsigned key) const
{
    return key % bucketCount();
}

std::size_t RoomDictionary::bucketCount() const
{
	return buckets_.size();
}

std::size_t RoomDictionary::size() const
{
	return entryCount_;
}

bool RoomDictionary::put(unsigned key, const std::string& value)
{
	std::size_t index = indexFor(key);
	
	for(auto& entry : buckets_[index])
	{
		if(entry.first == key)
		{
			entry.second = value;
			return false;
		}
	}
	buckets_[index].push_back(std::make_pair(key, value));
	
	entryCount_++;
	return true;
}

std::optional<std::string> RoomDictionary::find(unsigned key) const
{
	std::size_t index = indexFor(key);
	
	for(const auto& entry : buckets_[index])
	{
		if(entry.first == key)
		{
			return entry.second;
		}
	}
	
	return std::nullopt;
}

bool RoomDictionary::erase(unsigned key)
{
    std::size_t index = indexFor(key);

    for(auto it = buckets_[index].begin(); it != buckets_[index].end(); ++it)
    {
        if(it->first == key)
        {
            buckets_[index].erase(it);
            entryCount_--;
            return true;
        }
    }
    
    return false;
}