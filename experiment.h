#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "random220.h"

#ifndef EXPERIMENT
#define EXPERIMENT

const double W = 172823;

void experiment(const unsigned int M, std::ofstream* mout, std::ofstream* avgout) {
    using namespace std;

    // open ifstream and ofstreams
    ifstream dic("dictionary.txt");
    if(!dic.is_open()) {
        cerr << "OH FUCK OH GOD HELP" << endl;
        return;
    }

    hashtable<string, hash4> table; 
    //vector of all words to be tested (in and out)
    vector<string> words;
    //read in words one by one
    string str;
    while (dic >> str) {
        // p = 2M / W chance of a word getting selected
        if (bernoulli((2*M) / W)) {
            words.push_back(str);
            // 50/50 it is in the table?
            if(bernoulli(0.5)) {
                table.insert(str);
            }
        }
    } 

    // run the experiment
    double tests = 0;
    double comps = 0;

    // for all words in da vec
    for (string str : words) {
        // dont test everything lol
        if (bernoulli(1000.0 / words.size())) {
            tests++;
            comps += table.count_comparisons(str);
        }
    }
    
    *mout << M << endl;
    *avgout << comps/tests << endl;

    // cout << "test completed..." << endl;
}

#endif //EXPERIMENT