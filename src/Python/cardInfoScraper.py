import requests
import json
import bs4 as bs
import urllib.request
import os
import csv


def get_card_info(card_name):
    url = "https://api.scryfall.com/cards/named"
    params = {"fuzzy": card_name}
    response = requests.get(url, params=params)
    info = response.json()
    if info["object"] == "error":
        print(f"Error: {info['details']}")
        return None
    return info

card_to_get = input("Enter card name: ")
info = get_card_info(card_to_get)
print(info['tcgplayer_id'])
if info is None:
    exit()


#TODO: create a class that will hold all the card info


class Card:
    def __init__(self, name, info):
        self.name = name
        self.info = info

    #Declare Card class

    @classmethod
    def from_info(cls, info):
        """Create a Card object from a dictionary of card info."""
        name = info.get('name')
        return cls(name, info)
    
    def __str__(self):
        """Return a string representation of the Card."""
        return f"Card(name={self.name}, info={self.info})"

card = Card.from_info(info)

# for key, value in card.info.items():
#     print(f"{key}: {value}")

databasePath = os.getcwd()
pos = databasePath.find("cardDatabase")
if pos != -1:
    databasePath = databasePath[:pos + 12]  # 12 is the length of "cardDatabase"
databasePath += "/database/cardInfo.csv"

def write_csv_headers(card,filename=databasePath):
    keys_flag = False
    if os.path.exists(filename):
        with open(filename, mode='r', newline='') as file:
            reader = csv.reader(file)
            try:
                row = next(reader)
                if row == ["Keys Wriiten"]:
                    print(row)
                    keys_flag = True
                    return
            except StopIteration:
                pass
    if not keys_flag:
        with open(filename, mode='w', newline='') as file:
                writer = csv.writer(file)
                writer.writerow(["Keys Wriiten"])
                writer.writerow(card.info.keys())
                keys_flag = True                
                file.close()
        

def write_card_info_to_csv(card, filename=databasePath):
    with open(filename, mode='a', newline='') as file:
        writer = csv.writer(file)
        valueList = []
        for key, value in card.info.items():
            if value is None:
                value = "NA"
            if type(value) is list:
                value = str(value)
            if type(value) is dict:
                value = json.dumps(value)
            valueList.append(value)
        writer.writerow(valueList)


write_csv_headers(card)
write_card_info_to_csv(card)
print(f"Card information has been written to {databasePath}")
print()