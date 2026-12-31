#include <iostream>
#include "transactionManager.h"
#include <algorithm>
#include <utility>
#include <fstream>
#include "dateToString.h"
#include <sstream>
#include "parse.h"

/////////////// Create Transaction / ADD transaction //////////////////////////
std::optional<Transaction> TransactionManager::createTransaction(int id, double amount, TransactionType type, Category category,const std::string& description, Date date)
{
    switch(type)
    {
    case TransactionType::income:
    {
        return Transaction(id,amount,type,category,description,date);
    }
    case TransactionType::expenses:
    {
        return Transaction(id,amount,type,category,description,date);
    }
    default:
        return std::nullopt;
    }
}

bool TransactionManager::addTransaction(double amount,TransactionType type, Category category,const std::string& description, Date date)
{
    auto it = createTransaction(nextId,amount,type,category,description,date);
    if(it!=std::nullopt)
    {
        transactions.push_back((*it));
        nextId++;
        return true;
    }
    return false;

}
////////////////////////////////// END ////////////////////////////////////////


////////////////////////////////// VIEW FOR TRANSACTIONS ///////////////////////////////////
void TransactionManager::showAllTransactions() const
{
    for(const auto& transaction : transactions)
    {
        transaction.showTransaction();
    }
}
const Transaction* TransactionManager::seeSpecificTransactionById(int id) const
{
    for(const Transaction& transaction : transactions)
    {
        if(transaction.getId()==id)
        {
            return &transaction;
        }
    }
    return nullptr;
}
//////////////////////////////// END /////////////////////////////////////

///////////////////////////// Find Transaction /////////////////////////////////////
std::vector<Transaction>::iterator TransactionManager::findTransactionById(int id)
{
    return findTransactionBy([&id] (Transaction& transaction)
    {
        return transaction.getId()==id;
    });
}
std::vector<Transaction>::iterator TransactionManager::findTransactionByAmount(double amount)
{
    return findTransactionBy([&amount] (Transaction& transaction)
    {
        return transaction.getAmount()==amount;
    });
}
std::vector<Transaction>::iterator TransactionManager::findTransactionByType(TransactionType type)
{
    return findTransactionBy([&type] (Transaction& transaction)
    {
        return transaction.getType()==type;
    });
}
std::vector<Transaction>::iterator TransactionManager::findTransactionByCategory(Category category)
{
    return findTransactionBy([&category] (Transaction& transaction)
    {
        return transaction.getCategory()==category;
    });
}


//////////////////////////// SORT TRANSACTIONS BY DATE ///////////////////////////////////////////////
std::vector<const Transaction*> TransactionManager::sortAllTransactionsDate() const
{
    return sortTransactionsByDate([] (const Transaction& transaction)
    {
        return ((transaction.getType()==TransactionType::income) || (transaction.getType()==TransactionType::expenses));
    });
}
std::vector<const Transaction*> TransactionManager::sortIncomeTransactionByDate() const
{
    return sortTransactionsByDate([](const Transaction& transaction)
    {
        return transaction.getType()==TransactionType::income;
    });
}
std::vector<const Transaction*> TransactionManager::sortExpensesTransactionByDate() const
{
    return sortTransactionsByDate([](const Transaction& transaction)
    {
        return transaction.getType()==TransactionType::expenses;
    });
}

///////////////// MONTHLY FINANCE REPORT ////////////////////
MonthlyReport TransactionManager::monthFinanceReport(int month, int year) const
{
    MonthlyReport report;
    if(transactions.empty() || (!isThereAnyTransactions(month,year)))
    {
        return report;
    }
    report.month=month;
    report.year=year;
    report.income = countMonthlyIncome(month,year);
    report.expenses=countMonthlyExpenses(month,year);
    report.balance=report.income-report.expenses;
    auto it = mostExpensiveCategoryFromPeriod(month,year);
    if(it)
    {
        report.mostExpensiveCategory=(*it);
    }
    report.numberOfTransactions=countNumberOfTransactions(month,year);
    return report;
}

bool TransactionManager::isThereAnyTransactions(int month,int year) const
{
    bool check=false;
    for (const Transaction& transaction : transactions)
    {
        if(transaction.getMonth()==month && transaction.getYear()==year)
        {
            check=true;
            break;
        }
    }
    return check;
}

double TransactionManager::countMonthlyIncome(int month, int year) const
{
    return accumulate(transactions.begin(), transactions.end(), 0.0, [&month,&year] (double total, const Transaction& transaction)
    {
        if(transaction.getYear()==year && transaction.getMonth()==month && transaction.getType()==TransactionType::income)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}
double TransactionManager::countMonthlyExpenses(int month, int year) const
{
    return accumulate(transactions.begin(), transactions.end(), 0.0, [&month,&year] (double total, const Transaction& transaction)
    {
        if(transaction.getYear()==year && transaction.getMonth()==month && transaction.getType()==TransactionType::expenses)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}
std::optional<Category> TransactionManager::mostExpensiveCategoryFromPeriod(int month, int year) const
{
    std::vector<const Transaction*> expensesTransactions;
    if(transactions.empty())
    {
        return std::nullopt;
    }
    for (const Transaction& transaction : transactions)
    {
        if(transaction.getMonth()==month && transaction.getYear()==year)
        {
            if(transaction.getType()==TransactionType::expenses)
            {
                const Transaction* transactionPointer = &transaction;
                expensesTransactions.push_back(transactionPointer);
            }
        }
    }
    if(expensesTransactions.empty())
    {
        return std::nullopt;
    }
    std::optional<Category> mostExpensive;
    double maks=calculateCategoryAmount(expensesTransactions,Category::food);
    if(maks>0)
    {
        mostExpensive=Category::food;
    }
    double carAmount = calculateCategoryAmount(expensesTransactions,Category::car);
    if(maks<=carAmount)
    {
        maks=carAmount;
        mostExpensive=Category::car;
    }
    double homeAmount = calculateCategoryAmount(expensesTransactions,Category::home);
    if(maks<=homeAmount)
    {
        maks = homeAmount;
        mostExpensive=Category::home;
    }
    double holidayAmount=calculateCategoryAmount(expensesTransactions,Category::holiday);
    if(maks<=holidayAmount)
    {
        maks = holidayAmount;
        mostExpensive=Category::holiday;
    }
    double gymAmount=calculateCategoryAmount(expensesTransactions,Category::gym);
    if(maks<=gymAmount)
    {
        maks=gymAmount;
        mostExpensive=Category::gym;
    }
    double otherAmount=calculateCategoryAmount(expensesTransactions,Category::other);
    if(maks<=otherAmount)
    {
        maks=otherAmount;
        mostExpensive=Category::other;
    }
    return mostExpensive;
}

double TransactionManager::calculateCategoryAmount(std::vector<const Transaction*> expensesTransactions,Category category) const
{
    return accumulate(expensesTransactions.begin(), expensesTransactions.end(), 0.0, [&category] (double total,const Transaction* transaction)
    {
        if(transaction->getCategory()==category)
        {
            return total + transaction->getAmount();
        }
        return total;
    });
}


int TransactionManager::countNumberOfTransactions(int month, int year) const
{
    return count_if(transactions.begin(), transactions.end(), [&month,&year] (const Transaction& transaction)
    {
        return transaction.getMonth()==month && transaction.getYear()==year;
    });
}


///////////////////////// MONTHLY FINANCE COMPARISON//////////////////
MonthComparison TransactionManager::compareOfTwoMonths(MonthlyReport& firstMonth, MonthlyReport& secondMonth) const
{
    MonthComparison result;
    if(firstMonth.numberOfTransactions==0 && secondMonth.numberOfTransactions==0)
    {
        return result;
    }
    result.incomeDiffrence=countChangeOf(firstMonth.income,secondMonth.income);
    result.expensesDiffrence=countChangeOf(firstMonth.expenses, secondMonth.expenses);
    result.balanceDiffrence=countChangeOf(firstMonth.balance, secondMonth.balance);
    result.incomePrecentageChange=countPrecentageChangeOf(firstMonth.income,secondMonth.income);
    result.expensesPrecentageChange=countPrecentageChangeOf(firstMonth.expenses, secondMonth.expenses);
    result.balancePrecentageChange=countPrecentageChangeOf(firstMonth.balance, secondMonth.balance);
    return result;
}
double TransactionManager::countChangeOf(double firstAmount, double secondAmount) const
{
    double diffrence = std::abs(firstAmount-secondAmount);
    if(firstAmount<secondAmount)
    {
        return diffrence;
    }
    if(firstAmount>secondAmount)
    {
        return -diffrence;
    }
}
int TransactionManager::countPrecentageChangeOf(double firstAmount, double secondAmount) const
{
    if(firstAmount==0 && secondAmount==0)
    {
        return 0;
    }
    if(firstAmount==0 || secondAmount==0)
    {
        return 100;
    }
    return (secondAmount-firstAmount)/firstAmount*100;
}


/////////////////////////// SORT INCOME TRANSACTIONS /////////////////////////////////
std::vector<const Transaction*> TransactionManager::sortIncomeTransactionByAmount() const
{
    return sortedBy(([] (const Transaction& transaction)
    {
        return transaction.getType()==TransactionType::income;
    }),
    ([] (const Transaction* transactionA, const Transaction* transactionB)
    {
        return transactionA->getAmount()<transactionB->getAmount();
    }));
}

std::vector<const Transaction*> TransactionManager::sortIncomeTransactionById() const
{
    return sortedBy(([] (const Transaction& transaction)
    {
        return transaction.getType()==TransactionType::income;
    }),
    ([] (const Transaction* transactionA, const Transaction* transactionB)
    {
        return transactionA->getId()<transactionB->getId();
    }));
}


///////////////////////////////// REMOVE TRANSACTION /////////////////////////
bool TransactionManager::removeTransaction(std::vector<Transaction>::iterator it)
{
    if(it!=transactions.end())
    {
        transactions.erase(it);
        return true;
    }
    return false;
}
///////////////////////// END /////////////////////////////////////


///////////////////////////////  SHOW TRANSACTION BY ////////////////////////////
std::vector<Transaction> TransactionManager::showTransactionsByAmount(double amount) const
{
    return showTransactionsBy([&amount] (const Transaction& transaction)
    {
        return transaction.getAmount()==amount;
    });
}
std::vector<Transaction> TransactionManager::showTransactionsByType(TransactionType type) const
{
    return showTransactionsBy([&type](const Transaction& transaction)
    {
        return transaction.getType()==type;
    });
}
std::vector<Transaction> TransactionManager::showTransactionsByCategory(Category category) const
{
    return showTransactionsBy([&category] (const Transaction& transaction)
    {
        return transaction.getCategory()==category;
    });
}
///////////////////////////////// END //////////////////////////////////////


///////////////// STRUCT SEARCH TRANSACTIONS/////////////
std::vector<const Transaction*> TransactionManager::searchTransactions(TransactionsFilters filter) const
{
    std::vector<const Transaction*> result;
    if(transactions.empty())
    {
        return result;
    }
    for (const Transaction& transaction : transactions)
    {
        if(filter.amount && transaction.getAmount() != *filter.amount)
        continue;
        if(filter.category && transaction.getCategory() != *filter.category)
        continue;
        if(filter.type && transaction.getType() != *filter.type)
        continue;
        if(filter.dateFilter)
        {
            if(!searchByDate(transaction,*filter.dateFilter))
            {
                continue;
            }
        }
        result.push_back(&transaction);
    }
    return result;
}

///////////////// STRUCT DATE SEARCH ////////////////
bool TransactionManager::searchByDate(const Transaction& transaction,DateFilter dates) const
{
    if(transactions.empty())
    {
        return false;
    }
        if(dates.startDate && dates.endDate)
        {
            if(isDateBeforeOrAfter(transaction.getDate(),*dates.startDate)&& isDateBeforeOrAfter(*dates.endDate,transaction.getDate() ))
            {
                return true;
            }
        }
        if(dates.startDate && dates.endDate==std::nullopt)
        {
            if(isDateBeforeOrAfter(transaction.getDate(),*dates.startDate))
            {
                return true;
            }
        }
        if(dates.startDate==std::nullopt && dates.endDate)
        {
            if(isDateBeforeOrAfter(*dates.endDate,transaction.getDate()))
            {
                return true;
            }
        }
        if(!dates.startDate && !dates.endDate)
        {
            return true;
        }
}
bool TransactionManager::isDateBeforeOrAfter(Date firstDate, Date secondDate) const
{
    if(firstDate.getYear()>secondDate.getYear())
    {
        return true;
    }
    else if(firstDate.getYear()<secondDate.getYear())
    {
        return false;
    }
    else if(firstDate.getYear()==secondDate.getYear())
    {
        if(firstDate.getMonth()>secondDate.getMonth())
        {
            return true;
        }
        else if(firstDate.getMonth()<secondDate.getMonth())
        {
            return false;
        }
        else if(firstDate.getMonth()==secondDate.getMonth())
        {
            if(firstDate.getDay()>=secondDate.getDay())
            {
                return true;
            }
            else if(firstDate.getDay()<secondDate.getDay())
            {
                return false;
            }
        }
    }
    return false;
}
bool TransactionManager::isDateAfter(Date firstDate, Date secondDate) const
{
    if(firstDate.getYear()<secondDate.getYear())
    {
        return true;
    }
    if(firstDate.getMonth()<secondDate.getMonth())
    {
        return true;
    }
    if(firstDate.getDay()<=secondDate.getDay())
    {
        return true;
    }
    return false;
}
DateFilter TransactionManager::setDates() const
{
    DateFilter dateRange;
    Date startingDate(1,20,2010);
    Date endingDate(3,19,2021);
    dateRange.startDate= startingDate;
    dateRange.endDate=endingDate;
    return dateRange;
}

///////////////// CALCULATE PROCENT OF INCOME FROM ////////////////////////
double TransactionManager::calculateProcentIncomeFromWork() const
{
    return calculateProcentOfIncome([](double total, const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::work)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}
double TransactionManager::calculateProcentIncomeFromBusiness() const
{
    return calculateProcentOfIncome([](double total, const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::business)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}
///////////////////////////// END //////////////////////////////



///////////////////// CALCULATION PROCENT OF EACH EXPENSES//////////////////////////////////
double TransactionManager::calculateProcentExpensesOnCar() const
{
    return calculateProcentOfExpenses([](double total, const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::car)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}
double TransactionManager::calculateProcentExpensesOnHome() const
{
    return calculateProcentOfExpenses([](double total, const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::home)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}
double TransactionManager::calculateProcentExpensesOnHoliday() const
{
    return calculateProcentOfExpenses([](double total, const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::holiday)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}
double TransactionManager::calculateProcentExpensesOnGym() const
{
    return calculateProcentOfExpenses([](double total, const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::gym)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}
double TransactionManager::calculateProcentExpensesOnOther() const
{
    return calculateProcentOfExpenses([](double total, const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::other)
        {
            return total+transaction.getAmount();
        }
        return total;
    });
}

////////////////////////// CALCULATION /////////////////////////////////
double TransactionManager::showHighestExpense() const
{
    double amount = 0.0;
    if(transactions.empty())
    {
        return amount;
    }
    for (const Transaction& transaction : transactions)
    {
        if(transaction.getType()==TransactionType::expenses && transaction.getAmount()>amount)
        {
            amount=transaction.getAmount();
        }
    }

    return amount;
}

double TransactionManager::calculateCurrentBalance() const
{
    return calculateTotalIncome()-calculateTotalExpenses();
}
//////////////////////////////////////////////////////////////

////////////////////////////// CALCULATION TOTAL  INCOME/ EXPENSES///////////////////////////////
double TransactionManager::calculateTotalIncome() const
{
    return calculateAmount([](double amount, const Transaction& transaction)
    {
        if(transaction.getType()==TransactionType::income)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}
double TransactionManager::calculateTotalExpenses() const
{
    return calculateAmount([](double amount, const Transaction& transaction)
    {
        if(transaction.getType()==TransactionType::expenses)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}
///////////////// Calculation Categories Amount INCOME //////////////////////

double TransactionManager::calculateTotalIncomeFromWork() const
{
    return calculateAmount([](double amount,const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::work)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}
double TransactionManager::calculateTotalIncomeFromBusiness() const
{
    return calculateAmount([](double amount,const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::business)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}


//////////// CALCULATE TOTAL EXPENSES OF //////////////////////////
double TransactionManager::calculateTotalExpensesOnCar() const
{
    return calculateAmount([](double amount,const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::car)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}
double TransactionManager::calculateTotalExpensesOnHome() const
{
    return calculateAmount([](double amount,const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::home)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}
double TransactionManager::calculateTotalExpensesOnHoliday() const
{
    return calculateAmount([](double amount,const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::holiday)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}
double TransactionManager::calculateTotalExpensesOnGym() const
{
    return calculateAmount([](double amount,const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::gym)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}
double TransactionManager::calculateTotalExpensesOnOther() const
{
    return calculateAmount([](double amount,const Transaction& transaction)
    {
        if(transaction.getCategory()==Category::other)
        {
            return amount+transaction.getAmount();
        }
        else return amount;
    });
}
//////////////////////////////////////////////////////////////////////

auto TransactionManager::lambda(Category category) const
{
    return ([category] (double total, const Transaction& transaction)
    {
        if(transaction.getType()==TransactionType::expenses && transaction.getCategory()==category)
        {
            total+transaction.getAmount();
        }
        return total;
    });
}


/////////////////////////////// TEMPLATE /////////////////////////////
/*void TransactionManager::calculateProcentOfEachExpenses() const
{
    int car, home, holiday, gym, other;
    if(calculateTotalExpenses()==0)
    {
        std::cout<<"There is no expenses."<<std::endl;
        return;
    }
    int procentExpensesOnCar = calculateProcentOfExpenses(lambda(Category::car));

    int procentExpensesOnHome = calculateProcentOfExpenses(lambda(Category::home));
    int procentExpensesOnHoliday = calculateProcentOfExpenses(lambda(Category::holiday));
    int procentExpensesOnGym = calculateProcentOfExpenses(lambda(Category::gym));
    int procentExpensesOnOther = calculateProcentOfExpenses(lambda(Category::other));
    std::cout<<"Car: "<<procentExpensesOnCar<<"%"<<std::endl;
    std::cout<<"Home: "<<procentExpensesOnHome<<"%"<<std::endl;
    std::cout<<"Holiday: "<<procentExpensesOnHoliday<<"%"<<std::endl;
    std::cout<<"Gym: "<<procentExpensesOnGym<<"%"<<std::endl;
    std::cout<<"Other: "<<procentExpensesOnOther<<"%"<<std::endl;
}*/






////////////////////////// Modify TRansaction ///////////////////////////////
void TransactionManager::modifyAmountOfTransaction(std::vector<Transaction>::iterator it,double newAmount)
{
    if(it!=transactions.end())
    {
        (*it).changeAmount(newAmount);
    }
}
void TransactionManager::modifyTypeOfTransaction(std::vector<Transaction>::iterator it, TransactionType newType)
{
    if(it!=transactions.end())
    {
        (*it).changeType(newType);
    }
}
void TransactionManager::modifyCategoryOfTransaction(std::vector<Transaction>::iterator it, Category newCategory)
{
    if(it!=transactions.end())
    {
        (*it).changeCategory(newCategory);
    }
}
/*void TransactionManager::modifyDateOfTransaction(std::vector<Transaction>::iterator it, const std::string& newDate)
{
    if(it!=transactions.end())
    {
        (*it).changeDate(newDate);
    }
}*/
void TransactionManager::modifyDescriptionOfTransaction(std::vector<Transaction>::iterator it, const std::string& newDescription)
{
    if(it!=transactions.end())
    {
        (*it).changeDescription(newDescription);
    }
}



////////////////////////////////////////////////////////////
void TransactionManager::showChoosenTransactions(const std::vector<Transaction> result)
{
    for (const Transaction& transaction : result)
    {
        transaction.showTransaction();
    }
}


bool TransactionManager::isEnd(std::vector<Transaction>::iterator it)
{
    if(it==transactions.end())
    {
        return true;
    }
    return false;
}

std::size_t TransactionManager::checkInvalidRecords() const
{
    return invalidRecords.size();
}
//////////////////////////// OPERATION WITH FILES//////////////////////////////////
int TransactionManager::setHighestUsedId()
{
    if(transactions.empty())
    {
        return 0;
    }
    auto it = max_element(transactions.begin(), transactions.end(), [] (const Transaction& transaction1, const Transaction& transaction2)
    {
        return transaction1.getId()<transaction2.getId();
    });
    return (*it).getId();
}
bool TransactionManager::saveToFile()
{
    std::ofstream plik;
    plik.open("date.txt");
    if(!plik)
    {
        return false;
    }
    if(transactions.empty())
    {
        return false;
    }
    plik<<nextId<<std::endl;
    for (const Transaction& transaction : transactions)
    {
        plik<<transaction.getId()<<'|'<<transaction.getAmount()<<'|'<<typeToString(transaction.getType())<<'|'<<categoryToString(transaction.getCategory())<<'|'
            <<transaction.getDescription()<<'|'<<dateToString(transaction.getDate())<<std::endl;
    }
    plik.close();
    return true;
}

bool TransactionManager::loadFromFile()
{
    std::ifstream plik;
    plik.open("date.txt");
    if(!plik)
    {
        return false;
    }
    std::string line;
    std::string highestUsedIdStr,idStr, amountStr, typeStr,categoryStr, descriptionStr, dateDateStr;
    getline(plik,highestUsedIdStr);
    ParseResultInt highestUsedIdParse = tryParseId(highestUsedIdStr);
    while(getline(plik,line))
    {
        ParseTransactionResult loadedTransaction;
        invalidTransactionRecord invalidLoadedRecords;
        std::string invalidData, invalidReason;
        std::stringstream ss(line);
        if((!getline(ss,idStr,'|')) || (!getline(ss,amountStr,'|')) || (!getline(ss,typeStr,'|')) || (!getline(ss,categoryStr,'|')) ||
                (!getline(ss,descriptionStr,'|')) || (!getline(ss,dateDateStr,'|')) )
        {
            addInvalidRecord(line,"Missing record.");
            continue;
        }
        else if(idStr.empty() || amountStr.empty() || typeStr.empty() || categoryStr.empty() || descriptionStr.empty() || dateDateStr.empty())
        {
            addInvalidRecord(line,"Missing record.");
            continue;
        }
        else
        {
            loadedTransaction = tryParseTransaction(idStr,amountStr,descriptionStr,categoryStr,typeStr,dateDateStr);
        }
        if(loadedTransaction.status==ParseStatus::Success)
        {
            std::optional<Transaction> it;
            try
            {
                it = createTransaction(loadedTransaction.id,loadedTransaction.amount,loadedTransaction.type,
                                       loadedTransaction.category,loadedTransaction.description,*loadedTransaction.date);
            }
            catch(const std::invalid_argument& e)
            {
                std::cout<<"unssacesfull"<<std::endl;
                invalidData = idStr+'|'+amountStr+'|'+typeStr+'|'+categoryStr+'|'+descriptionStr+'|'+dateDateStr;
                invalidReason = statusToString(loadedTransaction.status);
                addInvalidRecord(invalidData,invalidReason);
            }
            catch(const std::out_of_range& e)
            {
                invalidData = idStr+'|'+amountStr+'|'+typeStr+'|'+categoryStr+'|'+descriptionStr+'|'+dateDateStr;
                invalidReason = statusToString(loadedTransaction.status);
                addInvalidRecord(invalidData,invalidReason);
            }
            if(it)
            {
                transactions.push_back(*it);
            }
        }
        else
        {
            invalidData = idStr+'|'+amountStr+'|'+typeStr+'|'+categoryStr+'|'+descriptionStr+'|'+dateDateStr;
            invalidReason = statusToString(loadedTransaction.status);
            addInvalidRecord(invalidData,invalidReason);
        }
    }
    if(highestUsedIdParse.status==ParseStatus::Success)
    {
        if(highestUsedIdParse.value<=setHighestUsedId())
        {
            nextId=setHighestUsedId()+1;
        }
        else nextId=highestUsedIdParse.value;
    }
    return true;
}


void TransactionManager::addInvalidRecord(const std::string& line,const  std::string& reason)
{
    invalidTransactionRecord invalidRecord;
    invalidRecord.setData(line);
    invalidRecord.setReason(reason);
    invalidRecords.push_back(invalidRecord);
}
