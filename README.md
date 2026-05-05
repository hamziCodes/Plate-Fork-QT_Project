# Plate & Fork 🍽️

A comprehensive desktop application built with C++ and the Qt Framework for managing culinary recipes and tracking kitchen stock/inventory. This project utilizes file handling to store and retrieve data locally.

## 🎓 Academic Context
This application was developed as the **Semester Project** for the **Computer Programming Lab** course at **Bahria University Islamabad, Pakistan**.

* **Course:** Computer Programming Lab
* **Instructor:** Burhan Abbassi
* **Developers:** * Syed Muhammad Hamza Sultan (01-134232-178)
  * Muhammad Shahzaib (01-134232-132)

## ✨ Key Features

### 1. Recipe Management
* **Browse & Search:** Read and present stored recipes in a list format. Use the text browser feature to search for specific recipes instantly.
* **Detailed View:** Select a recipe to view its description, prep time, cook time, ingredients, and step-by-step instructions.
* **Add Custom Recipes:** Users can input essential details and save custom recipes to the text file repository.
* **Interactive Cook Timer:** Features a built-in timer based on the recipe's required cooking time, complete with pause and resume functionalities.

### 2. Stock Management
* **Inventory Tracking:** Displays current ingredients in stock and their exact quantities.
* **Edit & Update:** Easily edit the quantity of existing ingredients and save the overwritten data.
* **Add New Items:** Add brand new ingredients and quantities to the stock list.
* **Smart Search:** Search bar to quickly find an ingredient. Matches are highlighted in red, and the view automatically scrolls to the matched item.

## 🛠️ Technologies Used
* **Language:** C++
* **Framework:** Qt Framework (Qt Widgets, Qt Designer)
* **IDE:** Qt Creator
* **Data Storage:** Local File Handling (`.txt` files)

## 🚀 How to Run the Project

### Prerequisites
* You must have **Qt Creator** and the **Qt Framework** installed on your system (preferably with a MinGW compiler).

### Installation & Setup
1. Clone this repository or download the project files.
2. Open **Qt Creator**.
3. Go to **File > Open File or Project...** and navigate to the project directory.
4. Select the **`main.pro`** file.
5. In the **Configure Project** screen, select your preferred kit (e.g., *Desktop Qt 6.x.x MinGW 64-bit*) and click **Configure Project**.

### ⚠️ Important Note on File Paths
This project uses local text files to act as its database (`recipes.txt` and `stock.txt`). By default, the code looks for these files in specific directories (e.g., `C:/Project Qt/Recipe_files/` and `C:/Project Qt/Stock_files/`). 
* Before running, either **create these directories and place the text files there**, OR **update the file paths** in `recipe.cpp` and `stock_shahzaib.cpp` to match the location of your local text files.

### Execution
* Click the **Green Play Button** (or press `Ctrl+R`) in the bottom-left corner of Qt Creator to build and run the application.

---
*Let the cooking adventures commence!*
