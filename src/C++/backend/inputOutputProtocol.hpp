#include <vector>
#include <string>
#include <fstream>
#include <unordered_map>
#include <iostream>


std::vector<std::string> getCardsFromFile(std::string &inFile)
{
	std::vector<std::string> cards;
	std::ifstream file(inFile);

	if (file.is_open())
    {
			/*
			 * File should only have names of cards.
			 */
			std::size_t pos;
      std::string line;
			std::string cardName;
			while (std::getline(file, line))
        {
					pos = line.find("x ");
					cardName = line.substr(pos + 2);
          cards.push_back(cardName);
        }
    }
	return cards;
}

void writeCardsToFile(std::string &outFile, std::vector<std::string> &cards)
{
	std::ofstream file(outFile);
	for (auto &card : cards)
    {
			file << card << std::endl;
    }
}

void addFileDataToDatabase(std::string &outFile, std::vector<std::string> &cards)
{

	//TODO: Check the existing database file
	if (std::filesystem::exists(outFile))
    {
			//TODO: Use scryr to get all the desired information for each card in the vector
			for (auto &card : cards)
        {
          
        }
    }
    
	//TODO: If the database file exists, compare the new information to the existing information
	//TODO: If the information is the same, delete the temporary file
	//TODO: If the information is different, append the new information to the database file
    
}
