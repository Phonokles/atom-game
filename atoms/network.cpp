#include "network.hpp"
#include <curl/curl.h>
#include <string>

namespace atoms {

static size_t curlSchreibt(char* ptr, size_t size, size_t nmemb, std::string* out) {
    out->append(ptr, size * nmemb);
    return size * nmemb;
}

CurlGlobal::CurlGlobal() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

CurlGlobal::~CurlGlobal() {
    curl_global_cleanup();
}

bool pubchemPruefen(const std::string& formel) {
    std::string url = "https://pubchem.ncbi.nlm.nih.gov/rest/pug/compound/fastformula/"
                    + formel + "/cids/TXT";
    std::string antwort;
    CURL* c = curl_easy_init();
    if (!c) return false;
    curl_easy_setopt(c, CURLOPT_URL, url.c_str());
    curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, curlSchreibt);
    curl_easy_setopt(c, CURLOPT_WRITEDATA, &antwort);
    curl_easy_setopt(c, CURLOPT_TIMEOUT, 8L);
    curl_easy_setopt(c, CURLOPT_FOLLOWLOCATION, 1L);
    CURLcode res = curl_easy_perform(c);
    long httpCode = 0;
    curl_easy_getinfo(c, CURLINFO_RESPONSE_CODE, &httpCode);
    curl_easy_cleanup(c);
    if (res != CURLE_OK) return false;
    return (httpCode == 200 && !antwort.empty() && antwort.find("Status: 404") == std::string::npos);
}

} // namespace atoms
