#include "R_commands.hpp"
#include "RInside.h"

#include "image_helper.hpp"
#include "../../../dependencies/imgui/imgui.h"
#include "../../../dependencies/imgui/backends/imgui_impl_glfw.h"
#include "../../../dependencies/imgui/backends/imgui_impl_opengl3.h"

Rcpp::DataFrame scryCards(std::string cardName, std::string databasePath, RInside &R);
void filterTable(std::string column, std::string value);
void listCards(Rcpp::DataFrame cards);
void wrangleData(std::vector<std::string> commands, RInside &R, bool debugMode);

static void CardImageDisplay(const char* imagePath, const char* cardName);




Rcpp::DataFrame scryCards(std::string cardName, std::string databasePath, RInside &R, bool debugMode)
{
	std::string command = R_commands::get_cards(cardName);
	R.parseEvalQ(command);
	std::vector<std::string> commands = R_commands::wrangle_card_data();
	wrangleData(commands, R, debugMode);
	Rcpp::DataFrame scryedCards = R.parseEval("scryedCards");
	if (debugMode)
		Rcpp::print(R["filtered_cards"]);
	listCards(scryedCards);
	return scryedCards;
}

void wrangleData(std::vector<std::string> commands, RInside &R, bool debugMode)
{
	for (auto &command : commands)
	{
		if (debugMode)
		{
			std::cerr << "!!\033[;31m DEBUG MESSAGE: " << command << "\033[0m" << std::endl;
			//debugRed(std::string(command));
		}
		R.parseEvalQ(command);
	}
	return;
}
void filterTable(std::string searchText)
{

	return;
}

void listCards(Rcpp::DataFrame cards)
{
	Rcpp::print(cards["name"]);
	return;
}

static void CardImageDisplay(const char* imagePath, const char* cardName)
{
	ImGui::Text("%s", cardName);
	if (ImGui::BeginItemTooltip())
  {
		ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
		DisplayImageFromFile(imagePath);
		ImGui::PopTextWrapPos();
		ImGui::EndTooltip();
	}
}


