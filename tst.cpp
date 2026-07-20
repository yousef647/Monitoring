#include <iostream>
#include <curl/curl.h>
#include <chrono>
#include <thread>
#include <vector>
#include <string>
using namespace std;

void pingSite(const string& url) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        cout << url << " -> init failed" << endl;
        return;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);

    CURLcode result = curl_easy_perform(curl);

    if (result == CURLE_OK) {
        long status_code;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);
        cout << url << " -> Status code: " << status_code << endl;
    } else {
        cout << url << " -> Request failed: " << curl_easy_strerror(result) << endl;
    }

    curl_easy_cleanup(curl);
}

int main() {
    // vector<string> sites = {
    //     "https://weggo.org/",
    //     "https://kodeyard.com/",
    //     "https://artofnatureeg.com/"
    // };  

    string sites[]={ "https://weggo.org/",
        "https://kodeyard.com/",
        "https://artofnatureeg.com/"};

    while (true) {
        for (const auto& site : sites) {
            pingSite(site);
        }

        this_thread::sleep_for(chrono::minutes(1));
    }

    return EXIT_SUCCESS;
}