#include "menu.h"
#include "input.h"
#include <conio.h>
using namespace std;

void Menu::menuRun()
{
    if(!transactions.loadFromFile())
    {
        cout<<"No existing transaction file found. Starting with empty transaction list."<<endl;
        pause();
    }
    if(transactions.checkInvalidRecords()>0)
    {
        cout<<"Number of invalid records: "<<transactions.checkInvalidRecords()<<endl;
        getch();
        system("cls");
    }
    mainMenu();
    if(!transactions.saveToFile())
    {
        cout<<"Records cound't be saved."<<endl;
    }
}
void Menu::mainMenu()
{
    while (true)
    {
        cout<<"1. Show all transactions."<<endl;
        cout<<"2. See specific transaction."<<endl;
        cout<<"3. Add transaction."<<endl;
        cout<<"4. Search transactions by:"<<endl;
        cout<<"5. Make calculations."<<endl;
        cout<<"6. Make specific calculations."<<endl;
        cout<<"7. Calculate percent of each expenses."<<endl;
        cout<<"8. Modify transaction."<<endl;
        cout<<"9. Remove transaction."<<endl;
        cout<<"10. Calculate percent of."<<endl;
        cout<<"11. Monthly report."<<endl;
        cout<<"12. Comparison of two months."<<endl;
        cout<<"13. Checking new."<<endl;
        cout<<"14. Exit."<<endl;
        MainMenuOption choice = static_cast<MainMenuOption>(getInt("Choose: ",1,14));
        switch(choice)
        {
        case MainMenuOption::ShowAllTransactions:
        {
            showAllTransactionsMenu();
            break;
        }
        case MainMenuOption::ShowSpecificTransaction:
        {
            seeSpecificTransactionMenu();
            break;
        }
        case MainMenuOption::AddTransaction:
        {
            addTransactionMenu();
            break;
        }
        case MainMenuOption::SearchTransactionsBy:
        {
            searchTransactionsByMenu();
            break;
        }
        case MainMenuOption::MakeCalculations:
        {
            makeCalculationsMenu();
            break;
        }
        case MainMenuOption::MakeSpecificCalculations:
        {
            makeSpecificCalculationsMenu();
            break;
        }
        case MainMenuOption::CalculatePrecentOfEachExpenses:
        {
            calculatePrecentOfEachExpensesMenu();
            break;
        }
        case MainMenuOption::ModifyTransaction:
        {
            modifyTransactionMenu();
            break;
        }
        case MainMenuOption::RemoveTransaction:
        {
            removeTransactionMenu();
            break;
        }
        case MainMenuOption::CalculateProcentOf:
        {
            calculateProcentOfMenu();
            break;
        }
        case MainMenuOption::MonthlyReport:
        {
            monthlyReportMenu();
            break;
        }
        case MainMenuOption::ComparisonOfTwoMonths:
        {
            comparisonOfTwoMonthsMenu();
            break;
        }
        case MainMenuOption::SearchTransactions:
        {
            searchTransactionsMenu();
            break;
        }
        case MainMenuOption::Exit:
        {
            cout<<"Goodbye."<<endl;
            return;
        }
        default:
        {
            cout<<"There is no such option in menu."<<endl;
            pause();
        }

        }
    }

}
void Menu::showAllTransactionsMenu()
{
    transactions.showAllTransactions();
    pause();
}
void Menu::seeSpecificTransactionMenu()
{
    cout<<"How would you like to find transaction to display."<<endl;
    auto it = findTransactionByMenu();
    if(!it)
    {
        pause();
        return;
    }
    if(transactions.isEnd(*it))
    {
        pause();
        return;
    }
    transactions.seeSpecificTransaction(*it);
    pause();
}

optional<std::vector<Transaction>::iterator> Menu::findTransactionByMenu()
{
    int searchId;
    double searchAmount;
    string typeStr, categoryStr;
    std::vector<Transaction>::iterator it;
    cout<<"1. By id."<<endl;
    cout<<"2. By amount."<<endl;
    cout<<"3. By type."<<endl;
    cout<<"4. By category."<<endl;
    cout<<"5. Exit."<<endl;
    FindTransactionBy choice = static_cast<FindTransactionBy>(getInt("Choose: ",1,5));
    switch(choice)
    {
    case FindTransactionBy::ById:
    {
        cout<<"Enter id: ";
        cin>>searchId;
        it=transactions.findTransactionById(searchId);
        break;
    }
    case FindTransactionBy::ByAmount:
    {
        cout<<"Enter amount: ";
        cin>>searchAmount;
        it=transactions.findTransactionByAmount(searchAmount);
        break;
    }
    case FindTransactionBy::ByType:
    {
        cout<<"Enter type: ";
        cin>>typeStr;
        it=transactions.findTransactionByType(stringToType(typeStr));
        break;
    }
    case FindTransactionBy::ByCategory:
    {
        cout<<"Enter category: ";
        cin>>categoryStr;
        it=transactions.findTransactionByCategory(stringToCategory(categoryStr));
        break;
    }
    case FindTransactionBy::Exit:
    {
        cout<<"Return to main menu."<<endl;
        return nullopt;
    }
    default:
        return nullopt;
    }
    if(transactions.isEnd(it))
    {
        cout<<"There is no such transaction."<<endl;
    }
    return it;
}

void Menu::addTransactionMenu()
{
    double amount = getDouble("Enter amount: ",1,100000);
    TransactionType type = getTransactionType("Enter type: ");
    Category category = getCategoryType("Enter category: ");
    string description = getDescription("Enter description (max 150 characters): ",1,150);
    optional<Date> date=returnDate("Enter date: ");
    if(date.has_value())
    {
        if(transactions.addTransaction(amount,type,category,description,*date))
        {
            cout<<"Transaction successfully added."<<endl;
        }
    }
    else cout<<"Cound't add transaction."<<endl;
    pause();
}

void Menu::searchTransactionsByMenu()
{
    vector<Transaction> result;
    cout<<"How would you like to search transactions(1.amount, 2.type, 3.category): "<<endl;
    SearchTransactionsBy choice = static_cast<SearchTransactionsBy>(getInt("Choose: ",1,3));
    switch(choice)
    {
    case SearchTransactionsBy::ByAmount:
    {
        result = transactions.showTransactionsByAmount(getDouble("Enter amount: ", 1, 30000));
        break;
    }
    case SearchTransactionsBy::ByType:
    {
        result = transactions.showTransactionsByType(getTransactionType("Enter type: "));
        break;
    }
    case SearchTransactionsBy::ByCategory:
    {
        result = transactions.showTransactionsByCategory(getCategoryType("Enter category: "));
        break;
    }
    case SearchTransactionsBy::Exit:
    {
        cout<<"Return to main menu."<<endl;
        return;
    }
    default:
        return;
    }
    if(result.empty())
    {
        cout<<"There is no transaction with this criteria."<<endl;
    }
    else transactions.showChoosenTransactions(result);
    pause();
}


void Menu::makeCalculationsMenu()
{
    double result;
    cout<<"1. Show highest expenses."<<endl;
    cout<<"2. Calculate current balance."<<endl;
    cout<<"3. Exit."<<endl;
    MakeCalculationsOf choice = static_cast<MakeCalculationsOf>(getInt("Choose: ",1, 3));
    switch(choice)
    {
    case MakeCalculationsOf::HighestExpenses:
    {
        result = transactions.showHighestExpense();
        break;
    }
    case MakeCalculationsOf::CurrentBalance:
    {
        result = transactions.calculateCurrentBalance();
        break;
    }
    case MakeCalculationsOf::Exit:
    {
        cout<<"Return to main menu."<<endl;
        pause();
        return;
    }
    default:
        return;
    }
    cout<<"Result: "<<result<<endl;
    pause();
}

void Menu::makeSpecificCalculationsMenu()
{
    double amount=0.0;
    cout<<"Which calculation would you like to do: "<<endl;
    cout<<"1. Total income."<<endl;
    cout<<"2. Total expenses."<<endl;
    cout<<"3. Income from work."<<endl;
    cout<<"4. Income from business."<<endl;
    cout<<"5. Expenses on car."<<endl;
    cout<<"6. Expenses on home."<<endl;
    cout<<"7. Expenses on holiday."<<endl;
    cout<<"8. Expenses on gym."<<endl;
    cout<<"9. Expenses on other."<<endl;
    cout<<"10. Exit."<<endl;
    ShowSpecificCalculation choice = static_cast<ShowSpecificCalculation>(getInt("Choose: ", 1, 10));
    switch(choice)
    {
    case ShowSpecificCalculation::TotalIncome:
    {
        amount = transactions.calculateTotalIncome();
        break;
    }
    case ShowSpecificCalculation::TotalExpenses:
    {
        amount = transactions.calculateTotalExpenses();
        break;
    }
    case ShowSpecificCalculation::IncomeFromWork:
    {
        amount = transactions.calculateTotalIncomeFromWork();
        break;
    }
    case ShowSpecificCalculation::IncomeFromBusiness:
    {
        amount = transactions.calculateTotalIncomeFromBusiness();
        break;
    }
    case ShowSpecificCalculation::ExpensesOnCar:
    {
        //  amount = transactions.calculateTotalExpensesOnCar();
        break;
    }
    case ShowSpecificCalculation::ExpensesOnHome:
    {
        amount = transactions.calculateTotalExpensesOnHome();
        break;
    }
    case ShowSpecificCalculation::ExpensesOnHoliday:
    {
        amount = transactions.calculateTotalExpensesOnHoliday();
        break;
    }
    case ShowSpecificCalculation::ExpensesOnGym:
    {
        amount = transactions.calculateTotalExpensesOnGym();
        break;
    }
    case ShowSpecificCalculation::ExpensesOnOther:
    {
        amount = transactions.calculateTotalExpensesOnOther();
        break;
    }
    case ShowSpecificCalculation::Exit:
    {
        cout<<"Back to main menu."<<endl;
        return;
    }
    default:
        return;
    }
    cout<<"Amount: "<<amount<<endl;
    pause();
}

void Menu::calculatePrecentOfEachExpensesMenu()
{
    // transactions.calculateProcentOfExpensesOnCar(Category::car);
    pause();
}

void Menu::modifyTransactionMenu()
{
    cout<<"Choose the way to find transaction to modify."<<endl;
    auto it = findTransactionByMenu();
    if(!it || transactions.isEnd(*it) )
    {
        cout<<"Return to main menu."<<endl;
        pause();
        return;
    }

    cout<<"What would you like to modify: "<<endl;
    cout<<"1. Amount."<<endl;
    cout<<"2. Type."<<endl;
    cout<<"3. Category."<<endl;
    cout<<"4. Description."<<endl;
    cout<<"5. Exit."<<endl;
    ModifyChoices choice = static_cast<ModifyChoices>(getInt("Choose: ",1,5));
    switch(choice)
    {
    case ModifyChoices::Amount:
    {
        transactions.modifyAmountOfTransaction(*it,getDouble("Enter new amount: ",1, 10000));
        break;
    }
    case ModifyChoices::Type:
    {
        transactions.modifyTypeOfTransaction(*it,getTransactionType("Enter new type: "));
        break;
    }
    case ModifyChoices::Category:
    {
        transactions.modifyCategoryOfTransaction(*it,getCategoryType("Enter new category: "));
        break;
    }
    case ModifyChoices::Description:
    {
        transactions.modifyDescriptionOfTransaction(*it,getDescription("Enter description: ", 1, 150));
        break;
    }
    case ModifyChoices::Exit:
    {
        cout<<"Return to main menu."<<endl;
        return;
    }
    default:
        return;
    }
    pause();
}

void Menu::removeTransactionMenu()
{
    cout<<"How would you like to find transaction to remove."<<endl;
    auto it = findTransactionByMenu();
    if(!it)
    {
        pause();
        return;
    }
    if(transactions.isEnd(*it))
    {
        cout<<"There is no such transaction."<<endl;
        pause();
        return;
    }
    bool resultOfDelate = transactions.removeTransaction(*it);
    if(resultOfDelate)
    {
        cout<<"Transaction has been delated."<<endl;
    }
    else cout<<"Transaction could't be delete."<<endl;
    pause();
}
void Menu::calculateProcentOfMenu()
{
    cout<<"What would you like to see."<<endl;
    cout<<"1. Income."<<endl;
    cout<<"2. Expenses."<<endl;
    cout<<"3. Exit."<<endl;
    CalculateWhat choice = static_cast<CalculateWhat>(getInt("Choose: ",1,3));
    switch(choice)
    {
    case CalculateWhat::Income:
    {
        incomeMenu();
        break;
    }
    case CalculateWhat::Expenses:
    {
        expensesMenu();
        break;
    }
    case CalculateWhat::Exit:
    {
        cout<<"Return to main menu."<<endl;
        break;
    }
    }
}

void Menu::incomeMenu()
{
    cout<<"1. Work. "<<endl;
    cout<<"2. Business. "<<endl;
    cout<<"3. Return to menu."<<endl;
    ProcentOfIncome choice = static_cast<ProcentOfIncome>(getInt("Choose: ",1,3));
    switch(choice)
    {
    case ProcentOfIncome::Work:
    {
        cout<<"Your earnings from work are: "<<transactions.calculateProcentIncomeFromWork()<<"%"<<endl;
        pause();
        break;
    }
    case ProcentOfIncome::Business:
    {
        cout<<"Your earnings from business are: "<<transactions.calculateProcentIncomeFromBusiness()<<"%"<<endl;
        pause();
        break;
    }
    case ProcentOfIncome::Exit:
    {
        cout<<"Return to main menu."<<endl;
        pause();
        break;
    }
    }
}

void Menu::expensesMenu()
{
    cout<<"1. Car."<<endl;
    cout<<"2. Home."<<endl;
    cout<<"3. Holiday."<<endl;
    cout<<"4. Gym."<<endl;
    cout<<"5. Other."<<endl;
    cout<<"6. Exit."<<endl;
    ProcentOfExpenses choice = static_cast<ProcentOfExpenses>(getInt("Choose: ",1,6));
    switch(choice)
    {
    case ProcentOfExpenses::Car:
    {
        cout<<"Your expenses on car: "<<transactions.calculateProcentExpensesOnCar()<<"%"<<endl;
        pause();
        break;
    }
    case ProcentOfExpenses::Home:
    {
        cout<<"Your expenses on home: "<<transactions.calculateProcentExpensesOnHome()<<"%"<<endl;
        pause();
        break;
    }
    case ProcentOfExpenses::Holiday:
    {
        cout<<"Your expenses on holiday: "<<transactions.calculateProcentExpensesOnHoliday()<<"%"<<endl;
        pause();
        break;
    }
    case ProcentOfExpenses::Gym:
    {
        cout<<"Your expenses on gym: "<<transactions.calculateProcentExpensesOnGym()<<"%"<<endl;
        pause();
        break;
    }
    case ProcentOfExpenses::Other:
    {
        cout<<"Your expenses on other: "<<transactions.calculateProcentExpensesOnOther()<<"%"<<endl;
        pause();
        break;
    }
    case ProcentOfExpenses::Exit:
    {
        cout<<"Return to main menu."<<endl;
        pause();
        break;
    }
    }
}
void Menu::monthlyReportMenu()
{
    MonthlyReport report=transactions.monthFinanceReport(getInt("Choose month: ",1,12),getInt("Choose year: ",1,2100));
    if(report.numberOfTransactions==0)
    {
        cout<<"There are no transactions in this period."<<endl;
        cout<<"Balance: "<<report.balance;
        pause();
        return;
    }
    cout<<"Income: "<<report.income<<endl;
    cout<<"Expenses: "<<report.expenses<<endl;
    cout<<"Balance: "<<report.balance<<endl;
    if(report.mostExpensiveCategory)
    {
        cout<<"Most expensive category: "<<categoryToString((*report.mostExpensiveCategory))<<endl;
    }
    cout<<"Number of transactions: "<<report.numberOfTransactions<<endl;
    pause();
}
void Menu::comparisonOfTwoMonthsMenu()
{
    cout<<"Choose months to compare."<<endl;
    cout<<"First month."<<endl;
    MonthlyReport report1=transactions.monthFinanceReport(getInt("Choose month: ",1,12),getInt("Choose year: ",1,2100));
    if(report1.numberOfTransactions==0)
    {
        cout<<"There are no transactions in this period."<<endl;
        cout<<"Balance: "<<report1.balance<<" from this period."<<endl;
        pause();
    }
    cout<<"Second month: "<<endl;
    MonthlyReport report2=transactions.monthFinanceReport(getInt("Choose month: ",1,12),getInt("Choose year: ",1,2100));
    if(report2.numberOfTransactions==0)
    {
        cout<<"There are no transactions in this period."<<endl;
        cout<<"Balance: "<<report2.balance<<" from this period."<<endl;
        pause();
    }
    MonthComparison monthsComparison = transactions.compareOfTwoMonths(report1, report2);
    cout<<"Months comparison : "<<report1.month<<"."<<report1.year<<" vs "<<report2.month<<"."<<report2.year<<endl;
    cout<<"Income diffrence: "<<monthsComparison.incomeDiffrence<<endl;
    cout<<"Expenses diffrence: "<<monthsComparison.expensesDiffrence<<endl;
    cout<<"Balance diffrence: "<<monthsComparison.balanceDiffrence<<endl;
    if(monthsComparison.incomePrecentageChange)
    {
        cout<<"Precentage income diffrence: "<<(*monthsComparison.incomePrecentageChange)<<endl;
    }
    if(monthsComparison.expensesPrecentageChange)
    {
        cout<<"Precentage expenses diffrence: "<<(*monthsComparison.expensesPrecentageChange)<<endl;
    }
    if(monthsComparison.balancePrecentageChange)
    {
        cout<<"Precentage balance change: "<<(*monthsComparison.balancePrecentageChange)<<endl;
    }
    pause();
}
void Menu::searchTransactionsMenu()
{
    cout<<"Choose how to search transactions."<<endl;
    vector<const Transaction*> result = transactions.searchTransactions(createTransactionsFilters());
    if(!result.empty())
    {
        for (const auto& transaction : result)
        {
            transaction->showTransaction();
        }
    }
    else cout<<"There is no transactions."<<endl;
    pause();
}
TransactionsFilters Menu::createTransactionsFilters()
{
    TransactionsFilters filters=TransactionsFilters{};
    cout<<"Configure your search."<<endl;
    cout<<"1. Add/change amount filter."<<endl;
    cout<<"2. Add/change transaction type."<<endl;
    cout<<"3. Add/change category."<<endl;
    cout<<"4. Add/change date range."<<endl;
    cout<<"5. Remove filter."<<endl;
    cout<<"6. Execute search."<<endl;
    FilterChoices choice=FilterChoices::Amount;
    while(choice!=FilterChoices::Search)
    {
        choice = static_cast<FilterChoices>(getInt("Choose: ",1,6));
        switch(choice)
        {
        case FilterChoices::Amount:
        {
            filters.amount=getDouble("Enter amount: ",1,10000);
            break;
        }
        case FilterChoices::Type:
        {
            filters.type=getTransactionType("Enter type: ");
            break;
        }
        case FilterChoices::Category:
        {
            filters.category=getCategoryType("Enter category: ");
            break;
        }
        case FilterChoices::Date:
        {
            pair<optional<Date>,optional<Date>> dates=dateRangeMenu();
            filters.dateFilter=DateFilter{};
            if(dates.first)
            {
                filters.dateFilter->startDate=dates.first;
            }
            if(dates.second)
            {
                filters.dateFilter->endDate=dates.second;
            }
            break;
        }
        case FilterChoices::Remove:
            {
                removalFilterMenu(filters);
                break;
            }
        case FilterChoices::Search:
            {
                transactions.searchTransactions(filters);
                break;
            }
        }
    }
    return filters;
}

pair<optional<Date>,optional<Date>> Menu::dateRangeMenu()
{
    optional<Date> startDate=nullopt;
    optional<Date> endDate=nullopt;
    int answer= getInt("Would you like to add start date, 1=yes, 2=no?",1,2);
    if(answer==1)startDate=returnDate("Enter start date: ");
    answer = getInt("Would you like to add end date, 1=yes, 2=no?",1,2);
    if(answer==1) endDate = returnDate("Enter end date: ");
    return {startDate,endDate};
}
void Menu::removalFilterMenu(TransactionsFilters& filters)
{
    cout<<"What would you like to remove."<<endl;
    cout<<"1. Amount."<<endl;
    cout<<"2. Type."<<endl;
    cout<<"3. Category."<<endl;
    cout<<"4. Dates."<<endl;
    cout<<"5. Finish."<<endl;
    while(true)
    {
        FilterRemoval choice = static_cast<FilterRemoval>(getInt("Choose: ",1,5));
        switch(choice)
        {
        case FilterRemoval::Amount:
            {
                filters.amount=nullopt;
                cout<<"Amount filter removed."<<endl;
                break;
            }
        case FilterRemoval::Type:
            {
                filters.type=nullopt;
                cout<<"Type filter removed."<<endl;
                break;
            }
        case FilterRemoval::Category:
            {
                filters.category=nullopt;
                cout<<"Category filter removed."<<endl;
                break;
            }
        case FilterRemoval::Date:
            {
                if(filters.dateFilter)
                {
                    dateRangeRemovalMenu(*filters.dateFilter);
                    cout<<"Date range removed."<<endl;
                }
                break;
            }
        case FilterRemoval::Finish:
            {
                return;
            }
        }
    }
}
void Menu::dateRangeRemovalMenu(DateFilter& dateFilter)
{
    cout<<"Which date would you like to remove."<<endl;
    cout<<"1. Start date."<<endl;
    cout<<"2. End date."<<endl;
    cout<<"3. Both."<<endl;
    DateRangeRemoval choice = static_cast<DateRangeRemoval>(getInt("Choose: ",1,3));
    switch(choice)
    {
    case DateRangeRemoval::StartDate:
        {
            dateFilter.startDate=nullopt;
            break;
        }
    case DateRangeRemoval::EndDate:
        {
            dateFilter.endDate=nullopt;
            break;
        }
    case DateRangeRemoval::Both:
        {
            dateFilter.startDate=nullopt;
            dateFilter.endDate=nullopt;
            break;
        }
    }
}
