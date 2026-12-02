class Twitter {
   public:
    Twitter() = default;

    void postTweet(int userId, int tweetId) { users_[userId].tweets.push_back({time_++, tweetId}); }
    
    vector<int> getNewsFeed(int userId) {
        std::priority_queue<Tweet> feed;
        std::vector<TweetId> posts;
        posts.reserve(10);

        auto user = users_.find(userId);
        if (user == users_.end()) return {};
        
        buildFeed(feed, user->second.tweets);

        for (auto followeeId : user->second.following) {
            auto followee = users_.find(followeeId);
            if (followee == users_.end()) continue;

            buildFeed(feed, followee->second.tweets);
        }

        while (posts.size() < 10 && !feed.empty()) {
            TweetId tweetId = feed.top().second;
            posts.push_back(tweetId);
            feed.pop();
        }
        return posts;
    }

    void follow(int followerId, int followeeId) {
        // A user cannot follow themself.
        if (followerId == followeeId) return;

        users_[followerId].following.insert(followeeId); 
    }

    void unfollow(int followerId, int followeeId) { 
        if (followerId == followeeId) return;

        users_[followerId].following.erase(followeeId); 
     } 

   private:
    using TweetId = int;
    using UserId = int;
    using Timestamp = int;
    using Tweet = std::pair<Timestamp, TweetId>;

    void buildFeed(std::priority_queue<Tweet>& feed, std::vector<Tweet>& tweets) {
        size_t i = 0;
        auto tweet = tweets.rbegin();
        while (tweet != tweets.rend() && i < 10) {
            feed.push(*tweet);
            tweet++;
            i++;
        }
    }

    struct User {
        std::unordered_set<UserId> following;
        std::vector<Tweet> tweets;
    };

    std::unordered_map<UserId, User> users_;
    int time_ = 0;
};
