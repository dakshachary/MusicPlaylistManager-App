#include <jni.h>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>

// ─────────────────────────────────────────
//  CLASS: Song
// ─────────────────────────────────────────
class Song {
private:
    std::string title;
    std::string artist;
    int duration; // seconds

public:
    // Constructor
    Song(std::string t, std::string a, int d)
            : title(t), artist(a), duration(d) {}

    // Getters
    std::string getTitle()  const { return title; }
    std::string getArtist() const { return artist; }
    int getDuration()       const { return duration; }

    // Format duration as mm:ss
    std::string getFormattedDuration() const {
        int m = duration / 60, s = duration % 60;
        return (m < 10 ? "0" : "") + std::to_string(m) + ":" +
               (s < 10 ? "0" : "") + std::to_string(s);
    }

    std::string toString() const {
        return "🎵 " + title + " — " + artist + " [" + getFormattedDuration() + "]";
    }
};

// ─────────────────────────────────────────
//  CLASS: Playlist  (inherits nothing here,
//         but owns a collection of Songs)
// ─────────────────────────────────────────
class Playlist {
private:
    std::string name;
    std::vector<Song> songs;   // STL is being used by " std::vector" , vector is a dynamic array

public:
    explicit Playlist(std::string n) : name(n) {}

    // Add a song
    void addSong(const Song& song) {
        songs.push_back(song);
    }

    // Remove by title (returns true if found & removed)
    bool removeSong(const std::string& title) {
        auto it = std::find_if(songs.begin(), songs.end(),
                               [&title](const Song& s) {
                                   return s.getTitle() == title;
                               });
        if (it != songs.end()) {
            songs.erase(it);
            return true;
        }
        return false;
    }

    // Get all songs as a formatted string
    std::string listSongs() const {
        if (songs.empty()) return "No songs in playlist.";
        std::ostringstream oss;
        for (size_t i = 0; i < songs.size(); ++i) {
            oss << (i + 1) << ". " << songs[i].toString() << "\n";
        }
        return oss.str();
    }

    int getSongCount() const { return (int)songs.size(); }
    std::string getName() const { return name; }

    // Total playlist duration
    std::string getTotalDuration() const {
        int total = 0;
        for (const auto& s : songs) total += s.getDuration();
        int h = total / 3600, m = (total % 3600) / 60, s = total % 60;
        return std::to_string(h) + "h " + std::to_string(m) + "m " + std::to_string(s) + "s";
    }
};

// ─────────────────────────────────────────
//  GLOBAL Playlist instance
// ─────────────────────────────────────────
static Playlist g_playlist("My Playlist");

// ─────────────────────────────────────────
//  JNI BRIDGE FUNCTIONS
// ─────────────────────────────────────────
extern "C" {

// Add a song
JNIEXPORT jstring JNICALL
Java_com_example_musicplaylist_MainActivity_nativeAddSong(
        JNIEnv* env, jobject,
        jstring jTitle, jstring jArtist, jint duration) {

    std::string title  = env->GetStringUTFChars(jTitle, nullptr);
    std::string artist = env->GetStringUTFChars(jArtist, nullptr);

    g_playlist.addSong(Song(title, artist, (int)duration));
    std::string msg = "✅ Added: " + title + " by " + artist;
    return env->NewStringUTF(msg.c_str());
}

// Remove a song
JNIEXPORT jstring JNICALL
Java_com_example_musicplaylist_MainActivity_nativeRemoveSong(
        JNIEnv* env, jobject, jstring jTitle) {

    std::string title = env->GetStringUTFChars(jTitle, nullptr);
    bool removed = g_playlist.removeSong(title);
    std::string msg = removed
                      ? "🗑️ Removed: " + title
                      : "❌ Song not found: " + title;
    return env->NewStringUTF(msg.c_str());
}

// List all songs
JNIEXPORT jstring JNICALL
Java_com_example_musicplaylist_MainActivity_nativeListSongs(
        JNIEnv* env, jobject) {

    std::string result = "📋 " + g_playlist.getName() +
                         " (" + std::to_string(g_playlist.getSongCount()) + " songs)\n" +
                         "⏱️ Total: " + g_playlist.getTotalDuration() + "\n\n" +
                         g_playlist.listSongs();
    return env->NewStringUTF(result.c_str());
}

} // extern "C"