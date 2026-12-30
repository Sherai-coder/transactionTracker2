#pragma once
#include "transactionManager.h"
#include <utility>

enum class MainMenuOption
{
    ShowAllTransactions=1,
    ShowSpecificTransaction,
    AddTransaction,
    SearchTransactionsBy,
    MakeCalculations,
    MakeSpecificCalculations,
    CalculatePrecentOfEachExpenses,
    ModifyTransaction,
    RemoveTransaction,
    CalculateProcentOf,
    MonthlyReport,
    ComparisonOfTwoMonths,
    SearchTransactions,
    Exit

};

enum class FindTransactionBy
{
    ById=1,
    ByAmount,
    ByType,
    ByCategory,
    Exit
};

enum class SearchTransactionsBy
{
    ByAmount=1,
    ByType,
    ByCategory,
    Exit
};

enum class MakeCalculationsOf
{
    HighestExpenses=1,
    CurrentBalance,
    Exit
};
enum class CalculateWhat
{
    Income=1,
    Expenses,
    Exit
};

enum class ProcentOfIncome
{
    Work=1,
    Business,
    Exit

};
enum class ProcentOfExpenses
{
    Car=1,
    Home,
    Holiday,
    Gym,
    Other,
    Exit
};

enum class ShowSpecificCalculation
{
    TotalIncome=1,
    TotalExpenses,
    IncomeFromWork,
    IncomeFromBusiness,
    ExpensesOnCar,
    ExpensesOnHome,
    ExpensesOnHoliday,
    ExpensesOnGym,
    ExpensesOnOther,
    Exit

};

enum class ModifyChoices
{
    Amount=1,
    Type=2,
    Category=3,
    Description,
    Exit
};
enum class FilterChoices
{
    Amount=1,
    Type,
    Category,
    Date,
    Remove,
    Search
};
enum class FilterRemoval
{
    Amount=1,
    Type,
    Category,
    Date,
    Finish
};
enum class DateRangeRemoval
{
    StartDate=1,
    EndDate,
    Both
};
class Menu
{
    TransactionManager& transactions;

public:
    Menu(TransactionManager& transactions) : transactions(transactions){}
    void menuRun();
    void mainMenu();
    void showAllTransactionsMenu();
    void seeSpecificTransactionMenu();
    std::optional<std::vector<Transaction>::iterator> findTransactionByMenu();
    void addTransactionMenu();
    void searchTransactionsByMenu();
    void makeCalculationsMenu();
    void makeSpecificCalculationsMenu();
    void calculatePrecentOfEachExpensesMenu();
    void modifyTransactionMenu();
    void removeTransactionMenu();
    void calculateProcentOfMenu();
    void incomeMenu();
    void expensesMenu();
    void monthlyReportMenu();
    void comparisonOfTwoMonthsMenu();
    void searchTransactionsMenu();
    TransactionsFilters createTransactionsFilters();
    std::pair<std::optional<Date>,std::optional<Date>> dateRangeMenu();
    void removalFilterMenu(TransactionsFilters& filters);
    void dateRangeRemovalMenu(DateFilter& dateFilter);
};
