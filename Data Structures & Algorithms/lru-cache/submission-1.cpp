class LRUCache {
public:
    LRUCache(int capacity) : capacity_{capacity}
    {}
    
    int get(int key) {
        auto it = lookUp_.find(key);
        if (it == lookUp_.end()) return -1;

        touch(it->second);
        return it->second->second;
    }
    
    void put(int key, int value) {
        auto it = lookUp_.find(key);
        if (it != lookUp_.end()) {
            it->second->second = value;
            touch(it->second);
        } else {
            if (cache_.size() == capacity_) {
                auto& back = cache_.back();
                lookUp_.erase(back.first);
                cache_.pop_back();
            }
            cache_.emplace_front(key, value);
            lookUp_[key] = cache_.begin();
        }
    }
private:
    std::list<std::pair<int, int>> cache_;
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> lookUp_;
    int capacity_;

    void touch(std::list<std::pair<int, int>>::iterator itr) {
        cache_.splice(cache_.begin(), cache_, itr);
    }
};
