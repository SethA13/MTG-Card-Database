#ifndef PARAMETERCHECKER_HPP
#define PARAMETERCHECKER_HPP

#include "debug.hpp"
#include <cstdlib>
#include <iomanip>
#include <ios>
#include <iostream>
#include <list>
#include <map>
#include <ostream>
#include <string>
#include <string_view>


class ParameterMap
{
public:
  struct Parameter
  {
    std::string name;
    std::string acceptedValues;
    std::string defaultValues;
    std::string description;
  };

private:
  std::map<std::string, std::string> parameterMap;

public:
  std::map<std::string, std::string> getParameterMap()
  {
    return this->parameterMap;
  }

  std::list<Parameter> acceptedParameters = {
    {"Name", "Value",  "Default",           "Description"},
    {"db",   "string", "./database/db.csv", "The file to read for data."},
  };

  inline std::map<std::string, std::string> addParametersToMap(int argc, char **argv)
  {

    for (int i = 0; i < argc; ++i)
      {
        DEBUG_MSG_NO_ARGS("yellow", "Parameters", "Looking for help.");
        INFO_MSG("Parameters", "Current evaluation item; {}",
                 std::string_view(argv[i]));

        if (std::string(argv[i]) == "--help")
          {
            displayHelpMessage();
          }



      }
    // Add default values
    for (auto &parameter : acceptedParameters)
      {
        parameterMap.emplace(parameter.name, parameter.defaultValues);
      }

    // Check all entered parameters
    for (int i = 0; i < argc - 1; i++)
      {
        INFO_MSG("Parameters", "Current evaluation item; {}",
                 std::string_view(argv[i]));
        // While the parameter is not a declaration, increment to the next one
        while (std::string(argv[i]).substr(0, 2) != "--")
          {
            DEBUG_MSG("yellow", "Parameters",
                      "While loop call. current parameter; {}",
                      std::string_view(argv[i]));
            i++;
          }

        // This should never happen, but will check anyway
        // If it's not a parameter declaration, increment
        if (std::string(argv[i]).substr(0, 2) != "--")
          {
            ERROR_MSG("Parameters",
                      "SHOULD NOT HAPPEN: Not equal if. Current parameter; {}",
                      std::string_view(argv[i]));
            i++;
          }

        if(std::string(argv[i]).substr(0, 2) == "--" && std::string(argv[i+1]).substr(0, 2) == "--")
          {
            parameterMap[std::string(argv[i]).substr(2)] = "true";
          }

        if (std::string(argv[i]).substr(0, 2) == "--" && std::string(argv[i+1]).substr(0, 2) != "--")
          {
            INFO_MSG("Parameters", "Adding {}, {}", std::string(argv[i]).substr(2), std::string(argv[i+1]));
            parameterMap[std::string(argv[i]).substr(2)] = std::string(argv[i+1]);
          }



      }
    DEBUG_MSG_NO_ARGS("green", "Parameters", "Map created. Returning to main.");
    return parameterMap;
  }

  // This message should be customized to each specific program's use case
  inline void displayHelpMessage()
  {
    std::cout << "-------------------------------\n";
    std::cout << "Usage: TextEditor [arg] [value]\n";
    std::cout << "-------------------------------\n\n";

    int namew = 0;
    int accValw = 0;
    int defValw = 0;
    int descriptionw = 0;

    // Not efficient to loop through twice
    // Maybe come up with better system later
    for (auto &parameter : acceptedParameters)
      {
        int currentNameLength = parameter.name.length();
        if (currentNameLength > namew)
          {
            namew = currentNameLength + 2;
          }

        int currentAccVal = parameter.acceptedValues.length();
        if (currentAccVal > accValw)
          {
            accValw = currentAccVal + 2;
          }

        int currentDefVal = parameter.defaultValues.length();
        if (currentDefVal > defValw)
          {
            defValw = currentDefVal + 2;
          }

        int currentDesLen = parameter.description.length();
        if (currentDesLen > descriptionw)
          {
            descriptionw = currentDesLen + 2;
          }
      }

    for (auto &parameter : acceptedParameters)
      {
        std::cout << std::left << std::setw(namew)        << parameter.name
                  <<              std::setw(accValw)      << parameter.acceptedValues
                  <<              std::setw(defValw)      << parameter.defaultValues
                  <<              std::setw(descriptionw) << parameter.description
                  << std::endl;
      }
    exit(0);
  }
};

#endif // PARAMETERCHECKER_HPP
