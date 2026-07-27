#include <string>
#include <iostream>
#include <vector>

namespace R_commands
{
	std::string get_cards(std::string cardName);
	void write_cards_to_database();
	std::vector<std::string> wrangle_card_data();

	std::string get_cards(std::string cardName)
	{
		std::cout << "Retrieving cards with: " << cardName << std::endl;
		std::string command = "scryed_cards <- scry_cards(\"" + cardName + "\")";
		return command;
	}

	std::vector<std::string> wrangle_card_data()
	{
		std::vector<std::string> commands;
		std::string command = "scryed_cards$color_identity <- sapply(scryed_cards$color_identity, function(x) paste(x, collapse = \",\"))";
		commands.push_back(command);

		command = "usd_price <- scryed_cards$prices[[1]][[\"usd\"]]";
		commands.push_back(command);

		command = "image <- scryed_cards$image_uris[[1]][[\"normal\"]]";
		commands.push_back(command);

		command = "filtered_cards <- scryed_cards %>% select(id, name, mana_cost, color_identity, cmc)";
		commands.push_back(command);

		command = "filtered_cards <- filtered_cards %>% mutate(usd_price, image)";
		commands.push_back(command);

		command = "scryedCards <- filtered_cards";
		commands.push_back(command);

		return commands;
	}

}




