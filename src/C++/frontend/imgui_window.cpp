#include "imgui_window.hpp"
#include "../backend/inputOutputProtocol.hpp"
#include "../../../include/utils/parameterChecker.hpp"

#include <map>
#include <vector>

int main(int argc, char** argv);


int main(int argc, char** argv)
{
  std::string projectPath = std::filesystem::current_path().string();
  size_t pos = projectPath.find("cardDatabase");
  bool debugMode = true;
  if (pos != std::string::npos)
  {
    projectPath = projectPath.substr(0, pos + 12); // 12 is the length of "cardDatabase"
  }

  std::string databasePath = projectPath + "/database/cardInfo.csv";

  static char searchText[256] = "";

  RInside R(argc, argv);              // create an embedded R instance

  R["txt"] = "R started!\n";	    // assign a char* (string) to 'txt'

  R.parseEvalQ("cat(txt)");           // eval the init string, ignoring any returns
  try
  {
    R.parseEvalQ("library(scryr)");
    R.parseEvalQ("library(tidyverse)");
    std::cout << "R libraries loaded" << std::endl;
  }
  catch(const std::exception& e)
  {
    std::cerr << e.what() << '\n';
  }

  ParameterMap parameterMap;

  if (auto search = parameterMap.getParameterMap().find("--database"); search != parameterMap.getParameterMap().end())
  {
		if(search->second != "true")
		{
			databasePath = search->second;
		}

		try
		{
			std::cout << "Getting cards from database; " << databasePath << std::endl;
			std::string command = "cards <- read.csv(\"" + databasePath + "\")";
			R.parseEvalQ(command);
			Rcpp::DataFrame cards = R.parseEval("cards");
			Rcpp::CharacterVector names = cards["name"];
			Rcpp::CharacterVector images = cards["image"];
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
			std::cout << "Starting main window" << std::endl;
			start_main_window(argc, argv, projectPath, cards, searchText, R, debugMode);
		}
		catch(const std::exception &e)
		{
			std::cerr << e.what() << std::endl;
		}
	}
	else if (auto search = parameterMap.getParameterMap().find("--file"); search != parameterMap.getParameterMap().end())
	{
		try
		{
			std::string file_path = search->second;
			std::vector<std::string> cards = getCardsFromFile(file_path);
			for (auto &card : cards)
			{
				std::cout << card << std::endl;
	 		}
			std::cout << "Starting main window" << std::endl;
			start_main_window(argc, argv, projectPath, cards, searchText, R, debugMode);
		}
		catch(const std::exception &e)
		{
			std::cerr << e.what() << std::endl;
		}
	}



  Rcpp::Rcout << "Exiting R..." << std::endl;
  R.parseEvalQ("q()");
  std::cout << "Exiting program..." << std::endl;
  return 0;
}
