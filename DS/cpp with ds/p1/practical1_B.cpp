#include<iostream>
#include<vector>
#include<ctime>
#include<algorithm>

using namespace std;
int main()
{
    int N;
    cout << "Enter the number of the words:";
    cin >> N;

    vector<string> words(N);
    cout << "Enter " << N << " words:" << endl;
    for (int i = 0; i < N; i++) {
        cin >> words[i];
    }

    srand(time(0));
    int rI = rand() % N;
    string word = words[rI];
    cout << "Random word: " << word << endl;

    string input;
    cout << "Enter the anagram of these random word:" << endl;
    cin >> input;

    if(word.length() != input.length()) {
        cout << "Entered word is not an anagram " << endl; 
    }
    else {
        string lowerword = word;
        string lowerinput = input;

        transform(lowerword.begin(),lowerword.end(),lowerword.begin(),::tolower);
        transform(lowerinput.begin(),lowerinput.end(),lowerinput.begin(),::tolower);

        sort(lowerword.begin(),lowerword.end());
        sort(lowerinput.begin(),lowerinput.end());

        if(lowerword == lowerinput) {
            cout << "Entered word is an anagram " << endl;
        }
        else {
            cout << "Entered word is not an anagram " << endl;
        }
    }
    return 0;
}