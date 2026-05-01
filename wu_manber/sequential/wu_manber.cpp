#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// size recommended by wu and manber
const int B = 2; // b = num chars used to index shift and index tables
const int HASH_SIZE = 1 << 16; // 2^16 = 65536
    // large enough for B = 2 byte hashes


// hash the last B characters of a window/B-length substring
int HashPattern(string& five_tuple, int tuple_index, int subpattern_length)
{
    int start = 0;
    for (int i = tuple_index; i < subpattern_length; i++) {
        start = start * 256 + static_cast<unsigned char>(five_tuple[i]);
    }
    return start; // used to index into shift and hash tables
}


// hash B chars starting at position tuple_index
int HashB(const string& five_tuple, int tuple_index)
{
    int start = 0;
    for (int i = 0; i < B; i++) {
        start = start * 256 + static_cast<unsigned char>(five_tuple[tuple_index + i]);
    }
    return start % HASH_SIZE;  // used for shift table lookups during the sliding window
}

// cached preprocessing tables so can reuse across all pkt queries
static vector<int> SHIFT;
static vector<vector<int>> HASH_TABLE;
static vector<int> PREFIX;
static vector<string> cached_patterns;
static int cached_m = 0;
static bool built = false;

void preprocess(vector<string>& five_tuples)
{
    int num_patterns = five_tuples.size();

    // error check
    if (num_patterns == 0) return;

    int m = five_tuples[0].length();

    SHIFT.assign(HASH_SIZE, m - B + 1);
    HASH_TABLE.assign(HASH_SIZE, vector<int>());
    PREFIX.assign(num_patterns, 0);
    cached_patterns = five_tuples;
    cached_m = m;

    for (int p = 0; p < num_patterns; p++) {
        string& five_tuple = five_tuples[p];

        // prefix table hashes first B chars of this pattern
        PREFIX[p] = HashB(five_tuple, 0);

        // shift table
        for (int i = 0; i <= m - B; i++) {
            int h = HashB(five_tuple, i);
            int shift_val = m - B - i;
            SHIFT[h] = min(SHIFT[h], shift_val);
        }

        // hash table: protect vector push_back
        int last_h = HashB(five_tuple, m - B);

        HASH_TABLE[last_h].push_back(p);

        
    }

    built = true;
}

// wu manber for lookup of rules in a packet payload
// five_tuples: list of all rules to search for
// text: packet payload to search in
bool WuManber(vector<string>& five_tuples, string& text)
{
    int num_patterns = five_tuples.size();
    int n = text.length();

    if (num_patterns == 0) return false;

    int m = cached_m;

    if (!built) {
        preprocess(five_tuples);
        m = cached_m;
    }

    // bounds check
    if (n < m) return false;
    if (m < B) return false;

    int i = m - 1;

    while (i < n) {
        int h = HashB(text, i - B + 1); // get shift table lookup idx
        int shift = SHIFT[h];

        if (shift == 0) {
            int prefix_h = HashB(text, i - m + 1);

            for (size_t j = 0; j < HASH_TABLE[h].size(); j++) {
                int p = HASH_TABLE[h][j];
                if (PREFIX[p] == prefix_h) {
                    // only if preflix lookup matches curr hash, run full string compare
                    if (text.compare(i - m + 1, m, cached_patterns[p]) == 0) {
                        return true;
                    }
                }
            }

            i += 1;
        } else {
            i += shift;
        }
    }

    return false;
}