#include <sys/util.h>

#include "list.h"

char* wordList[WORD_LIST_COUNT] = {"time", "be", "good", "to", "the", "person", "have", "new", "of", "and", "year", "do", "first", "in", "a", "way", "say", "last", "for", "that", "day", "get", "long", "on", "thing", "make", "great", "with", "it", "man", "go", "little", "at", "not", "world", "know", "own", "by", "he", "life", "take", "other", "from", "as", "hand", "see", "old", "up", "you", "part", "come", "right", "about", "this", "child", "think", "big", "into", "but", "eye", "look", "high", "over", "his", "woman", "want", "different", "after", "they", "place", "give", "small", "her", "work", "use", "large", "she", "week", "find", "next", "or", "case", "tell", "early", "an", "point", "ask", "young", "will", "government", "important", "my", "company", "seem", "few", "one", "number", "feel", "public", "all", "group", "try", "bad", "would", "problem", "leave", "same", "there", "fact", "call", "able", "their", "terminal", "jump", "some", "course", "allocate", "quick", "could", "bin", "expect", "slim", "since", "script", "set", "shady", "those", "console", "develop", "linear", "through", "label", "equal", "off", "integer", "float", "imaginary", "each", "decimal", "program", "quiet", "plane", "note", "shell", "class", "differential", "string", "though", "order", "normal", "exit", "static", "search", "system", "net", "current", "capacity", "moment", "tension", "relative", "shook", "rap", "game", "might", "if", "any", "still", "type", "is", "back", "select", "these", "alike", "very", "name", "like", "source", "segment", "key", "yet", "major", "freak", "zero", "trace", "uniform", "underground", "lace", "until", "raw", "theme", "matrix", "again", "mechanical", "rotate", "fuel", "plan", "while", "hurt", "sauce", "commit"};

char* randomWord() {

    int index = randInt(0, WORD_LIST_COUNT - 1);

    return wordList[index];

}