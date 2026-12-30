#pragma once
#include <iostream>
#include "transaction.h"
#include <vector>
#include <optional>
#include <algorithm>
#include <numeric>

struct DateFilter
{
    std::optional<Date> startDate=std::nullopt;
    std::optional<Date> endDate=std::nullopt;
    bool isValidDateFilter() const
    {
        if(startDate && endDate)
        {
            if(startDate->getYear()<endDate->getYear())
            {
                return true;
            }
            else if(startDate->getYear()>endDate->getYear())
            {
                return false;
            }
            else
            {
                if(startDate->getMonth()<endDate->getMonth())
                {
                    return true;
                }
                else if(startDate->getMonth()>endDate->getMonth())
                {
                    return false;
                }
                else
                {
                    if(startDate->getDay()<=endDate->getDay())
                    {
                        return true;
                    }
                    else if(startDate->getDay()>endDate->getDay())
                    {
                        return false;
                    }
                }
            }
        }
        else return true;
    }
};


struct MonthlyReport
{
    int month=1;
    int year=2000;
    double income =0.0;
    double expenses=0.0;
    double balance=0.0;
    std::optional<Category> mostExpensiveCategory;
    int numberOfTransactions=0;
    MonthlyReport() = default;
    MonthlyReport(int month,int year,double income, double expenses, double balance, std::optional<Category> mostExpensiveCategory, int numberOfTransactions) :
        month(month),year(year),income(income),expenses(expenses),balance(balance),mostExpensiveCategory(mostExpensiveCategory),numberOfTransactions(numberOfTransactions)
    {
        if(month<1 || month>12)
        {
            throw std::invalid_argument("The month number must be in the range 1 to 12.");
        }
        if(year<1 || year>2100)
        {
            throw std::invalid_argument("The year number must be in the range 1 to 2100.");
        }
    }
};

struct MonthComparison
{
    MonthlyReport firstMonth;
    MonthlyReport secondMonth;

    double incomeDiffrence=0.0;
    double expensesDiffrence=0.0;
    double balanceDiffrence=0.0;

    std::optional<double> incomePrecentageChange=std::nullopt;
    std::optional<double> expensesPrecentageChange=std::nullopt;
    std::optional<double> balancePrecentageChange=std::nullopt;
};

struct TransactionsFilters
{
    std::optional<double> amount = std::nullopt;
    std::optional<TransactionType> type = std::nullopt;
    std::optional<Category> category = std::nullopt;
    std::optional<DateFilter> dateFilter = std::nullopt;
};



struct invalidTransactionRecord
{
    std::string data;
    std::string reason;
    void setData(const std::string& information)
    {
        data=information;
    }
    void setReason(const std::string& information)
    {
        reason=information;
    }
};
class TransactionManager
{
    std::vector<Transaction> transactions;
    std::vector<invalidTransactionRecord> invalidRecords;
    int nextId=1;
public:
    std::optional<Transaction> createTransaction(int id, double amount, TransactionType type, Category category,const std::string& description, Date date);
    bool addTransaction(double amount,TransactionType type, Category category,const std::string& description, Date date);
    int setHighestUsedId();

    void showAllTransactions() const;
    void seeSpecificTransaction(std::vector<Transaction>::iterator it) const;

    ///////////// Find Transaction By ///////////////////////
    template <typename FindHow>
    std::vector<Transaction>::iterator findTransactionBy(FindHow findhow);
    std::vector<Transaction>::iterator findTransactionById(int id);
    std::vector<Transaction>::iterator findTransactionByAmount(double amount);
    std::vector<Transaction>::iterator findTransactionByType(TransactionType type);
    std::vector<Transaction>::iterator findTransactionByCategory(Category category);
    //std::vector<Transaction>::iterator findTransactionByDate(const std::string& date);

    ///////////// Filter Transaction /////////////////
    template <typename SearchTransactionsBy>
    std::vector<Transaction> showTransactionsBy(SearchTransactionsBy searchtransactionsby) const;
    std::vector<Transaction> showTransactionsByAmount(double amount) const;
    std::vector<Transaction> showTransactionsByType(TransactionType type) const;
    std::vector<Transaction> showTransactionsByCategory(Category category) const;



    ///////////////// STRUCT SEARCH TRANSACTIONS/////////////
    std::vector<const Transaction*> searchTransactions(TransactionsFilters filter) const;


    ///////////////// STRUCT DATE SEARCH ////////////////
    bool searchByDate(const Transaction& transaction,DateFilter date) const;
    DateFilter setDates() const;
    bool isDateBeforeOrAfter(Date firstDate, Date secondDate) const;
    bool isDateAfter(Date firstDate, Date secondDate) const;


    ///////////////////// SORT TRANSACTION BY DATE //////////////////////////
    template <typename SortWhich>
    std::vector<const Transaction*> sortTransactionsByDate(SortWhich sortwhich) const;
    std::vector<const Transaction*> sortAllTransactionsDate() const;
    std::vector<const Transaction*> sortIncomeTransactionByDate() const;
    std::vector<const Transaction*> sortExpensesTransactionByDate() const;



    ///////////////// MONTHLY FINANCE REPORT ////////////////////
    MonthlyReport monthFinanceReport(int month, int year) const;
    bool isThereAnyTransactions(int month,int year) const;
    double countMonthlyIncome(int month, int year) const;
    double countMonthlyExpenses(int month, int year) const;
    std::optional<Category> mostExpensiveCategoryFromPeriod(int month, int year) const;
    int countNumberOfTransactions(int month, int year) const;
    /* template <typename CalculateCategoryAmount>
     double calculateCategoryAmount(std::vector<const Transaction*> expensesTransactions,CalculateCategoryAmount CCA) const;*/
    double calculateCategoryAmount(std::vector<const Transaction*> expensesTransactions,Category category) const;


    //////////////////// MONTHLY FINANCE COMPARISON///////////////////
    MonthComparison compareOfTwoMonths(MonthlyReport& firstMonth, MonthlyReport& secondMonth) const;
    double countChangeOf(double firstAmount, double secondAmount) const;
    int countPrecentageChangeOf(double firstAmount, double secondAmount) const;



    //////////// SORT INCOME TRANSACTION BY ///////////////////
    template <typename SortWhich, typename SortHow>
    std::vector<const Transaction*> sortedBy(SortWhich sortwhich,SortHow sorthow) const;
    std::vector<const Transaction*> sortIncomeTransactionByAmount() const;
    std::vector<const Transaction*> sortIncomeTransactionById() const;

    ///////////// Calculation//////////////
    double showHighestExpense() const;
    double calculateCurrentBalance() const;

    ///////////////// Calculation Categories Amount //////////////////////
    template <typename CalculateWhat>
    double calculateAmount(CalculateWhat calculatewhat) const;
    double calculateTotalIncome() const;
    double calculateTotalExpenses() const;
    //////////// expeness OF //////////////
    double calculateTotalExpensesOnCar() const;
    double calculateTotalExpensesOnHome() const;
    double calculateTotalExpensesOnHoliday() const;
    double calculateTotalExpensesOnGym() const;
    double calculateTotalExpensesOnOther() const;
    ///////////// total income From ////////////
    double calculateTotalIncomeFromWork() const;
    double calculateTotalIncomeFromBusiness() const;

    template <typename ProcentOf>
    int calculateProcentOfIncome(ProcentOf procentOf) const;
    double calculateProcentIncomeFromWork() const;
    double calculateProcentIncomeFromBusiness() const;


    template <typename ProcentOf>
    int calculateProcentOfExpenses(ProcentOf procentOf) const;
    double calculateProcentExpensesOnCar() const;
    double calculateProcentExpensesOnHome() const;
    double calculateProcentExpensesOnHoliday() const;
    double calculateProcentExpensesOnGym() const;
    double calculateProcentExpensesOnOther() const;

    /////////////////////////// INCOME ///////////////////////////////



    //double calculateProcentExpensesOnCar() const;
    auto lambda(Category category) const;

    ///////////////// Calculation % of Expenses///////////////////////////
    void calculateProcentOfEachExpenses() const;




    /////////////////// Modify Transaction ////////////////////////////
    void modifyAmountOfTransaction(std::vector<Transaction>::iterator it,double newAmount);
    void modifyTypeOfTransaction(std::vector<Transaction>::iterator it,TransactionType newType);
    void modifyCategoryOfTransaction(std::vector<Transaction>::iterator it,Category newCategory);
    //void modifyDateOfTransaction(std::vector<Transaction>::iterator it,const std::string& newDate);
    void modifyDescriptionOfTransaction(std::vector<Transaction>::iterator it,const std::string& newDescription);


    bool removeTransaction(std::vector<Transaction>::iterator it);

    void showChoosenTransactions(const std::vector<Transaction> result);

    bool isEnd(std::vector<Transaction>::iterator it);

    /////////////////////// OPERATION WITH FILES ////////////////////////
    bool saveToFile();
    bool loadFromFile();
    void addInvalidRecord(const std::string& line,const  std::string& reason);
    std::size_t checkInvalidRecords() const;

};

template <typename ProcentOf>
int TransactionManager::calculateProcentOfExpenses(ProcentOf procentOf) const
{
    if(transactions.empty())
    {
        return 0;
    }
    double amount=accumulate(transactions.begin(), transactions.end(), 0.0, procentOf);
    if(calculateTotalExpenses()<=0 || amount<=0)
    {
        return 0;
    }
    return (amount/calculateTotalExpenses())*100;
}

template <typename ProcentOf>
int TransactionManager::calculateProcentOfIncome(ProcentOf procentOf) const
{
    if(transactions.empty())
    {
        return 0;
    }
    double amount = accumulate(transactions.begin(), transactions.end(), 0.0, procentOf);
    if(calculateTotalIncome()<=0 || amount<=0)
    {
        return 0;
    }
    return (amount/calculateTotalIncome())*100;
}


template <typename FindHow>
std::vector<Transaction>::iterator TransactionManager::findTransactionBy(FindHow findhow)
{
    if(transactions.empty())
    {
        return transactions.end();
    }
    auto it = find_if(transactions.begin(), transactions.end(), findhow);
    if(it!=transactions.end())
    {
        return it;
    }
    return transactions.end();
}

template <typename SearchTransactionsBy>
std::vector<Transaction> TransactionManager::showTransactionsBy(SearchTransactionsBy searchtransactionsby) const
{
    std::vector<Transaction>result;
    std::copy_if(transactions.begin(), transactions.end(),std::back_inserter(result), searchtransactionsby);
    return result;
}

template <typename CalculateWhat>
double TransactionManager::calculateAmount(CalculateWhat calculatewhat) const
{
    if(transactions.empty())
    {
        return 0.0;
    }
    return accumulate(transactions.cbegin(), transactions.cend(), 0.0,calculatewhat);
}


/*template <typename CalculateCategoryAmount>
double TransactionManager::calculateCategoryAmount(std::vector<const Transaction*> expensesTransactions,CalculateCategoryAmount CCA) const
{
    if(expensesTransactions.empty())
    {
        return 0.0;
    }
    return accumulate(expensesTransactions.begin(), expensesTransactions.end(), 0.0, CCA);
}*/

template <typename SortWhich,typename SortHow>
std::vector<const Transaction*> TransactionManager::sortedBy(SortWhich sortwhich,SortHow sorthow) const
{
    std::vector<const Transaction*> result;
    if(transactions.empty())
    {
        return result;
    }
    for (const Transaction& transaction : transactions)
    {
        if(sortwhich(transaction))
        {
            const Transaction* wsk = &transaction;
            result.push_back(wsk);
        }
    }
    if(result.empty())
    {
        return result;
    }
    sort(result.begin(), result.end(),sorthow);
    return result;
}


template <typename SortWhich>
std::vector<const Transaction*> TransactionManager::sortTransactionsByDate(SortWhich sortwhich) const
{
    std::vector<const Transaction*> sortedDate;
    if(transactions.empty())
    {
        return sortedDate;
    }
    for (const Transaction& transaction : transactions)
    {
        if(sortwhich(transaction))
        {
            sortedDate.push_back(&transaction);
        }
    }
    if(sortedDate.empty())
    {
        return sortedDate;
    }
    sort (sortedDate.begin(), sortedDate.end(), [] (const Transaction* transactionA, const Transaction* transactionB)
    {
        if (transactionA->getYear()!=transactionB->getYear())
        {
            return transactionA->getYear()<transactionB->getYear();
        }
        else if(transactionA->getMonth()!=transactionB->getMonth())
        {
            return transactionA->getMonth()<transactionB->getMonth();
        }
        return transactionA->getDay()<transactionB->getDay();
    });
    return sortedDate;
}
