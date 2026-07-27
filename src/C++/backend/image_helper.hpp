#include <curl/curl.h>
#include <curl/easy.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

#include <imgui.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp);
bool DownloadImage(const std::string& url, std::vector<char>& image_data);
GLuint LoadTextureFromMemory(const unsigned char* image_data, int image_width, int image_height);
void DisplayImageFromURL(const std::string& url);

// Function to write data received by libcurl to a vector
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
  ((std::vector<char>*)userp)->insert(((std::vector<char>*)userp)->end(), (char*)contents, (char*)contents + size * nmemb);
  return size * nmemb;
}

// Function to download image from URL and save to a file
bool DownloadImage(const std::string& url, const std::string& file_path)
{
  std::cout << "Downloading image from URL: " << url << std::endl;
  CURL* curl;
  FILE* file;
  curl = curl_easy_init();
  if (curl)
  {
    file = fopen(file_path.c_str(), "wb");
    if (file)
    {
      std::cout << "Writiing image to file: " << file_path << std::endl;
      curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
      curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
      CURLcode res = curl_easy_perform(curl);
      curl_easy_cleanup(curl);
      fclose(file);
      return (res == CURLE_OK);
    }
    else
    {
      std::cerr << "Failed to open file: " << file_path << std::endl;
    }
  }
  else
  {
    std::cerr << "Failed to start curl" << std::endl;
  }
  return false;
}

// Function to load image data into OpenGL texture
GLuint LoadTextureFromMemory(const unsigned char* image_data, int image_width, int image_height)
{
  GLuint texture_id;
  glGenTextures(1, &texture_id);
  glBindTexture(GL_TEXTURE_2D, texture_id);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image_width, image_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  return texture_id;
}

// Function to display image from file
void DisplayImageFromFile(const std::string& file_path)
{
  int image_width, image_height, channels;
  unsigned char* data = stbi_load(file_path.c_str(), &image_width, &image_height, &channels, 4);
  if (data)
  {
    GLuint texture_id = LoadTextureFromMemory(data, image_width, image_height);
    stbi_image_free(data);
    ImGui::Image((void*)(intptr_t)texture_id, ImVec2(image_width, image_height));
  }
  else
  {
    std::cerr << "Failed to load image from file: " << file_path << std::endl;
  }
}
