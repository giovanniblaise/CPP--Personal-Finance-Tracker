#ifndef APP_CATEGORIES_H
#define APP_CATEGORIES_H

inline const char* const kPresetCategories[] = {
    "All",
    "Food",
    "Housing",
    "Transportation",
    "Utilities",
    "Entertainment",
    "Healthcare",
    "Education",
    "Shopping",
    "Travel",
    "Personal",
    "Salary",
    "Other",
};

inline const int kPresetCategoryCount =
    sizeof(kPresetCategories) / sizeof(kPresetCategories[0]);

#endif
