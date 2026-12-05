/**************************
 * Author: Ivanova Ksenia *
 * Variant: 6             *
 * Name: Laba 8           *
 **************************/

#include <iostream>
#include <stdexcept>
#include <string>
#include <iomanip>
#include <cmath>

const int MIN_AGE = 0;
const int MAX_AGE = 120;
const int CHILD_AGE_LIMIT = 7;
const int TEEN_AGE_LIMIT = 17;

const double MIN_PRICE = 1.0;
const double MAX_PRICE = 10000.0;

/*Parses an integer from a string.
 *Throws invalid_argument if the string contains trailing characters.*/
int parseInteger(const std::string& text) {
  size_t used = 0;
  int value = std::stoi(text, &used);
  if (used != text.size()) {
    throw std::invalid_argument("Extra characters after integer");
  }
  return value;
}

/* Parses a double from a string.
 * Throws invalid_argument if the string contains trailing characters
 * or represents a non-finite number.*/
double parseDouble(const std::string& text) {
  size_t used = 0;
  double value = std::stod(text, &used);
  if (used != text.size()) {
    throw std::invalid_argument("Extra characters after number");
  }
  if (!std::isfinite(value)) {
    throw std::invalid_argument("Number is not finite");
  }
  return value;
}

/** Calculates the ticket price based on age and base price.
 * Throws out_of_range if age or price is outside the allowed limits.
 * Returns 0.0 for children under 7, half price for ages 7-17, full price otherwise.*/
double calculateTicketPrice(int age, double basePrice) {
  if (age < MIN_AGE || age > MAX_AGE) {
    throw std::out_of_range("Age must be between 0 and 120");
  }
  if (basePrice < MIN_PRICE || basePrice > MAX_PRICE) {
    throw std::out_of_range("Price must be between 1 and 10000");
  }

  if (age < CHILD_AGE_LIMIT) {
    return 0.0;
  } else if (age >= CHILD_AGE_LIMIT && age <= TEEN_AGE_LIMIT) {
    return basePrice / 2.0;
  } else {
    return basePrice;
  }
}

int main() {
  bool keepRunning = true;

  while (keepRunning) {
    try {
      std::string ageText;
      std::string priceText;

      std::cout << "Enter age (0-120): ";
      if (!std::getline(std::cin, ageText)) {
        throw std::runtime_error("Failed to read age");
      }

      std::cout << "Enter base price (1-10000): ";
      if (!std::getline(std::cin, priceText)) {
        throw std::runtime_error("Failed to read price");
      }

      int age = parseInteger(ageText);
      double basePrice = parseDouble(priceText);

      double finalPrice = calculateTicketPrice(age, basePrice);

      std::cout << "Ticket price: " << std::fixed << std::setprecision(2) << finalPrice << " rub." << std::endl;

    } catch (const std::invalid_argument& error) {
      std::cerr << "Invalid number format: " << error.what() << std::endl;
    } catch (const std::out_of_range& error) {
      std::cerr << "Invalid value: " << error.what() << std::endl;
    } catch (const std::exception& error) {
      std::cerr << "Operation failed: " << error.what() << std::endl;
    }

    std::cout << "Do you want to calculate another ticket? (y/n): ";
    std::string answer;
    std::getline(std::cin, answer);

    if (answer != "y" && answer != "Y") {
      keepRunning = false;
    }
  }

  return 0;
}
