#include <iostream>
#include <vector>
#include <string>

class PotionRecipe
{
private:
    std::string potionName_;
    std::vector<std::string> ingredients_;

public:
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName_(name), ingredients_(ingredients) {
    }

    const std::string& GetPotionName() const
    {
        return potionName_;
    }

    const std::vector<std::string>& GetIngredients() const
    {
        return ingredients_;
    }
};

class AlchemyWorkshop
{
private:
    std::vector<PotionRecipe> recipes_;

public:

    // 레시피 추가
    void AddRecipe(const std::string& name, const std::vector<std::string>& ingredients)
    {
        recipes_.push_back(PotionRecipe(name, ingredients));

        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다.\n";
    }

    // 전체 레시피 출력
    void DisplayAllRecipes() const
    {
        if (recipes_.empty())
        {
            std::cout << "등록된 레시피가 없습니다.\n";
            return;
        }

        std::cout << "\n--- 전체 레시피 ---\n";

        for (const PotionRecipe& r : recipes_)
        {
            std::cout << "물약 이름: " << r.GetPotionName() << "\n";
            std::cout << "재료: ";

            const std::vector<std::string>& ing = r.GetIngredients();

            for (size_t i = 0; i < ing.size(); i++)
            {
                std::cout << ing[i];

                if (i < ing.size() - 1)
                    std::cout << ", ";
            }

            std::cout << "\n\n";
        }
    }

    PotionRecipe SearchRecipeByName(const std::string& name) const
    {
        for (const PotionRecipe& r : recipes_)
        {
            if (r.GetPotionName() == name)
            {
                return r;
            }
        }

        std::cout << "해당 이름의 레시피가 없습니다.\n";

        return PotionRecipe("NONE", {});
    }

    std::vector<PotionRecipe> SearchRecipeByIngredient(const std::string& ingredient) const
    {
        std::vector<PotionRecipe> result;

        for (const PotionRecipe& r : recipes_)
        {
            const std::vector<std::string>& ing = r.GetIngredients();

            for (const std::string& item : ing)
            {
                if (item == ingredient)
                {
                    result.push_back(r);
                    break;
                }
            }
        }

        return result;
    }
};

int main()
{
    AlchemyWorkshop myWorkshop;

    while (true)
    {
        std::cout << "\n* 연금술 공방 관리 시스템\n";
        std::cout << "1. 레시피 추가\n";
        std::cout << "2. 모든 레시피 출력\n";
        std::cout << "3. 이름으로 검색\n";
        std::cout << "4. 재료로 검색\n";
        std::cout << "5. 종료\n";
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cout << "숫자를 입력해주세요.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1)
        {
            std::string name;

            std::cout << "물약 이름: ";
            std::cin.ignore();
            std::getline(std::cin, name);

            std::vector<std::string> ingredients;
            std::string ingredient;

            std::cout << "재료 입력 (끝 입력 시 종료)\n";

            while (true)
            {
                std::cout << "재료: ";
                std::getline(std::cin, ingredient);

                if (ingredient == "끝")
                    break;

                ingredients.push_back(ingredient);
            }

            if (!ingredients.empty())
                myWorkshop.AddRecipe(name, ingredients);
        }

        else if (choice == 2)
        {
            myWorkshop.DisplayAllRecipes();
        }

        else if (choice == 3)
        {
            std::string name;

            std::cout << "검색할 물약 이름: ";
            std::cin.ignore();
            std::getline(std::cin, name);

            PotionRecipe result = myWorkshop.SearchRecipeByName(name);

            if (result.GetPotionName() != "NONE")
            {
                std::cout << "검색 성공: " << result.GetPotionName() << "\n";
            }
        }

        else if (choice == 4)
        {
            std::string ingredient;

            std::cout << "검색할 재료: ";
            std::cin.ignore();
            std::getline(std::cin, ingredient);

            std::vector<PotionRecipe> results =
                myWorkshop.SearchRecipeByIngredient(ingredient);

            std::cout << ingredient << "가 포함된 레시피 수: "
                << results.size() << "\n";

            for (const PotionRecipe& r : results)
            {
                std::cout << "- " << r.GetPotionName() << "\n";
            }
        }

        else if (choice == 5)
        {
            std::cout << "공방을 닫습니다.\n";
            break;
        }

        else
        {
            std::cout << "잘못된 선택입니다.\n";
        }
    }

    return 0;
}