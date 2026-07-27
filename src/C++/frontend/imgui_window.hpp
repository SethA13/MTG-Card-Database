#include "keyCallback.hpp"

#include "../backend/csv_access.hpp"

#include <math.h>
#include <stdio.h>
#include <filesystem>
#include <RInside.h>


// Global Variables
int WIDTH = 1280;
int HEIGHT = 720;



// Function prototypes
void start_main_window(int argc, char *argv[], std::string projectPath, Rcpp::DataFrame cards, char searchText[256], RInside &R, bool debugMode);
inline void databaseWindow(std::string projectPath, Rcpp::DataFrame cards, char searchText[256], RInside &R, bool debugMode,
													 bool &show_card_selection, Rcpp::DataFrame &scryedCards);
inline void setupDatabaseTable(Rcpp::DataFrame cards, char searchText[256], std::string projectPath, RInside &R, bool debugMode);
inline void colorPickerWindow(bool &colorPickerActive, ImVec4 &backgroundColor);

static void glfw_error_callback(int error, const char* description);


static void glfw_error_callback(int error, const char* description)
{
  fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}


void start_main_window(int argc, char *argv[], std::string projectPath, Rcpp::DataFrame cards, char searchText[256], RInside &R, bool debugMode)
{

  // Create GLFW context
  glfwSetErrorCallback(glfw_error_callback);
  if (!glfwInit())
    exit(1);

  // Decide GL+GLSL versions
#if defined(IMGUI_IMPL_OPENGL_ES2)
  // GL ES 2.0 + GLSL 100
  const char* glsl_version = "#version 100";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
  glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#elif defined(__APPLE__)
  // GL 3.2 + GLSL 150
  const char* glsl_version = "#version 150";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 3.2+ only
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // Required on Mac
#else
  // GL 3.0 + GLSL 130
  const char* glsl_version = "#version 130";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
  //glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 3.2+ only
  //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // 3.0+ only
#endif

  // Get the primary monitor
  GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();

  // Get the work area of the monitor
  const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor);
  int monitorWidth = mode->width;
  int monitorHeight = mode->height;

	// Calculate the window position for centering
  int windowPosX = (monitorWidth - WIDTH) / 2;
  int windowPosY = ((monitorHeight - HEIGHT) / 2 - 10);

  // Create window with graphics context
  GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Card Manager", nullptr, nullptr);
  if (window == nullptr)
    exit(1);
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1); // Enable vsync

  glfwSetWindowPos(window, windowPosX, windowPosY);
  glfwSetKeyCallback(window, keyCallback);

  // Setup Dear ImGui context
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO(); (void)io;
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

  // Setup Dear ImGui style
  ImGui::StyleColorsDark();
  //ImGui::StyleColorsLight();

  // Setup Platform/Renderer backends
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init(glsl_version);

  // Load Fonts
  // - If no fonts are loaded, dear imgui will use the default font. You can also load multiple fonts and use ImGui::PushFont()/PopFont() to select them.
  // - AddFontFromFileTTF() will return the ImFont* so you can store it if you need to select the font among multiple.
  // - If the file cannot be loaded, the function will return a nullptr. Please handle those errors in your application (e.g. use an assertion, or display an error and quit).
  // - The fonts will be rasterized at a given size (w/ oversampling) and stored into a texture when calling ImFontAtlas::Build()/GetTexDataAsXXXX(), which ImGui_ImplXXXX_NewFrame below will call.
  // - Use '#define IMGUI_ENABLE_FREETYPE' in your imconfig file to use Freetype for higher quality font rendering.
  // - Read 'docs/FONTS.md' for more instructions and details.
  // - Remember that in C/C++ if you want to include a backslash \ in a string literal you need to write a double backslash \\ !
  // - Our Emscripten build process allows embedding fonts to be accessible at runtime from the "fonts/" folder. See Makefile.emscripten for details.
  //io.Fonts->AddFontDefault();
  //io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\segoeui.ttf", 18.0f);
  //io.Fonts->AddFontFromFileTTF("../../misc/fonts/DroidSans.ttf", 16.0f);
  //io.Fonts->AddFontFromFileTTF("../../misc/fonts/Roboto-Medium.ttf", 16.0f);
  //io.Fonts->AddFontFromFileTTF("../../misc/fonts/Cousine-Regular.ttf", 15.0f);
  //io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\ArialUni.ttf", 18.0f, nullptr, io.Fonts->GetGlyphRangesJapanese());
  //IM_ASSERT(font != nullptr);
	bool show_demo_window = false;
	bool colorPickerActive = false;
	bool show_card_selection = false;
	bool show_database = true;
	ImVec4 backgroundColor = ImVec4(0.096f, 0.566f, 0.936f, 0.50f);
	bool filter_window = false;
	Rcpp::DataFrame scryedCards;

  while (!glfwWindowShouldClose(window))
  {
    glfwPollEvents();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    if (show_demo_window)
    {
      ImGui::ShowDemoWindow(&show_demo_window);
    }

    if (colorPickerActive)
    {
      colorPickerWindow(colorPickerActive, backgroundColor);
    }

		if (show_database)
    {
      databaseWindow(projectPath, cards, searchText, R, debugMode, show_card_selection, scryedCards);
    }

		if (show_card_selection)
		{
			if(ImGui::BeginTable("Card Selection", 2))
			{
				ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch);
				ImGui::TableSetupColumn("Select", ImGuiTableColumnFlags_WidthStretch);
				ImGui::TableHeadersRow();
			}
			Rcpp::CharacterVector names = scryedCards["name"];
			Rcpp::CharacterVector images = scryedCards["image"];
			for (int i = 0; i < names.size(); i++)
			{
				std::string name = Rcpp::as<std::string>(names[i]);
				std::string image_url = Rcpp::as<std::string>(images[i]);
				std::string image_prefix = projectPath + "/images/";
				std::string file_path = image_prefix + name + ".jpg";
				if (!std::filesystem::exists(file_path))
				{
					DownloadImage(image_url, file_path);
				}
			}
			ImGui::EndTable();
		}


    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(backgroundColor.x * backgroundColor.w,
								 backgroundColor.y * backgroundColor.w,
								 backgroundColor.z * backgroundColor.w,
								 backgroundColor.w);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
  }

  // Cleanup
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  glfwDestroyWindow(window);
  glfwTerminate();

  return;
}

inline void colorPickerWindow(bool &colorPickerActive, ImVec4 &backgroundColor)
{
  // Create a window called "My First Tool", with a menu bar.
  ImGui::Begin("Color Picker", &colorPickerActive, ImGuiWindowFlags_MenuBar);
  if (ImGui::BeginMenuBar())
  {
    if (ImGui::BeginMenu("File"))
    {
      if (ImGui::MenuItem("Close"))  { colorPickerActive = false; }
      ImGui::EndMenu();
    }
    ImGui::EndMenuBar();
  }

  // Edit a color stored as 4 floats
  ImGui::ColorEdit3("clear color", (float*)&backgroundColor);
  ImGui::End();
  return;
}

inline void databaseWindow(std::string projectPath, Rcpp::DataFrame cards, char searchText[256], RInside &R, bool debugMode,
													 bool &show_card_selection, Rcpp::DataFrame &scryedCards)
{
  if (ImGui::Begin("Card Database"))
  {
    setupDatabaseTable(cards, searchText, projectPath, R, debugMode);
		ImGui::Separator();
		ImGui::Text("Search:");
		ImGui::InputText("Search", searchText, 256);
		if (ImGui::Button("Retrieve Cards"))
		{
			show_card_selection = true;
			scryedCards = scryCards(searchText, projectPath, R, debugMode);
		}

		if (ImGui::Button("Filter Table"))
		{
			filterTable(searchText);
		}
		ImGui::End();
  }
  return;
}

inline void setupDatabaseTable(Rcpp::DataFrame cards, char searchText[256], std::string projectPath, RInside &R, bool debugMode)
{
  if (ImGui::BeginTable("CardsTable", 5))
  {
    ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("Color Identity", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("Mana Cost", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("CMC", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableHeadersRow();

    // Access the columns
    Rcpp::CharacterVector ids = cards["id"];
    Rcpp::CharacterVector names = cards["name"];
    Rcpp::CharacterVector color_identities = cards["color_identity"];
    Rcpp::CharacterVector mana_costs = cards["mana_cost"];
    Rcpp::CharacterVector cmcs = cards["cmc"];

		for (int card = 0; card < cards.nrow(); card++)
    {
      std::string image_path = projectPath + "/images/" + Rcpp::as<std::string>(names[card]).c_str() + ".jpg";
      ImGui::TableNextRow();
      ImGui::TableSetColumnIndex(0);
      // Display Card ID as text
      ImGui::Text("%s", Rcpp::as<std::string>(ids[card]).c_str());
      ImGui::TableSetColumnIndex(1);
      // Display Card Name as text with link to image
      CardImageDisplay(image_path.c_str(), Rcpp::as<std::string>(names[card]).c_str());
      ImGui::TableSetColumnIndex(2);
      // Display Card Color Identity as text
			ImGui::Text("%s", Rcpp::as<std::string>(color_identities[card]).c_str());
      ImGui::TableSetColumnIndex(3);
      // Display Card Mana Cost as text
      ImGui::Text("%s", Rcpp::as<std::string>(mana_costs[card]).c_str());
      ImGui::TableSetColumnIndex(4);
      // Display Card CMC as text
      ImGui::Text("%s", Rcpp::as<std::string>(cmcs[card]).c_str());
    }

    ImGui::EndTable();
  }
}
