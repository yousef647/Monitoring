#include <iostream>
#include <curl/curl.h>
#include <chrono>
#include <thread>
using namespace std;

int main() {
    while (true) {
        CURL* curl = curl_easy_init();
        if (!curl) {
            cout << "init failed" << endl;
        } else {
            curl_easy_setopt(curl, CURLOPT_URL, "https://weggo.org/");
            curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);

            CURLcode result = curl_easy_perform(curl);

            if (result == CURLE_OK) {
                long status_code;
                curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);
                cout << "Status code: " << status_code << endl;
            } else {
                cout << "Request failed: " << curl_easy_strerror(result) << endl;
            }

            curl_easy_cleanup(curl);
        }

        this_thread::sleep_for(chrono::minutes(15));
    }

    return EXIT_SUCCESS;
}