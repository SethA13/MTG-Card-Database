library(scryr)
library(tidyverse)

card_name <- commandArgs(trailingOnly = TRUE)
retrieved_card <- scry_card_name(card_name, mode = "fuzzy")

retrieve_and_write <- function(retrieved_card) {
  write_delim(retrieved_card, "~/Documents/cardDatabase/database/cardInfo.csv", append = TRUE, delim = "/")
}

retrieve_and_write(retrieved_card)