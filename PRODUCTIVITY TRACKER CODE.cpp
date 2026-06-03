#include <iostream>
#include <string>
#include <stack>

using namespace std;

struct Activity
{
    string name;
    float hours;
    Activity *next;
};

class ProductivityTracker
{
    Activity *head;

public:
    ProductivityTracker()
    {
        head = NULL;
    }

    stack<Activity> history;

    void addActivity(string name, float hours)
    {
        Activity *newNode = new Activity;

        newNode->name = name;
        newNode->hours = hours;
        newNode->next = head;

        head = newNode;

        history.push(*newNode);
    }

    void undoLast()
    {
        if(history.empty())
        {
            cout << "\nNothing to undo.\n";
            return;
        }

        Activity last = history.top();
        history.pop();

        Activity *temp = head;
        Activity *prev = NULL;

        while(temp != NULL)
        {
            if(temp->name == last.name &&
               temp->hours == last.hours)
            {
                if(prev == NULL)
                    head = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "\nLast activity removed.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }
    }

    void generateReport()
    {
        float productive = 0;
        float entertainment = 0;
        float exercise = 0;

        Activity *temp = head;

        while(temp != NULL)
        {
            if(temp->name == "Coding" ||
               temp->name == "Reading" ||
               temp->name == "Studying")
            {
                productive += temp->hours;
            }

            else if(temp->name == "Exercise")
            {
                exercise += temp->hours;
            }

            else
            {
                entertainment += temp->hours;
            }

            temp = temp->next;
        }

        float total = productive + entertainment + exercise;

        cout << "\n\n===== MONTHLY REPORT =====\n";

        cout << "Productive Hours : " << productive << endl;
        cout << "Entertainment Hours : " << entertainment << endl;
        cout << "Exercise Hours : " << exercise << endl;
        cout << "Total Hours : " << total << endl;

        float score = ((productive + exercise) / total) * 100;

        cout << "\nLifestyle Score : " << score << "%\n";

        if(score >= 75)
        {
            cout << "Excellent Lifestyle\n";
        }
        else if(score >= 50)
        {
            cout << "Good Lifestyle\n";
        }
        else
        {
            cout << "Needs Improvement\n";
        }

        cout << "\nSuggestions:\n";

        if(exercise < 20)
            cout << "- Increase physical activity.\n";

        if(productive < entertainment)
            cout << "- Reduce social media and gaming.\n";

        if(productive < 60)
            cout << "- Spend more time on studies and reading.\n";
    }
};

int main()
{
    ProductivityTracker tracker;

    int n;

    cout << "SCREEN TIME & LIFESTYLE TRACKER\n";

    cout << "\nNumber of activities: ";
    cin >> n;

    cin.ignore();

    for(int i = 0; i < n; i++)
    {
        string activity;
        float hours;

        cout << "\nActivity Name: ";
        getline(cin, activity);

        cout << "Hours Per Month: ";
        cin >> hours;

        cin.ignore();

        tracker.addActivity(activity, hours);
    }

    int choice;

    cout << "\nUndo last activity? (1-Yes 0-No): ";
    cin >> choice;

    if(choice == 1)
        tracker.undoLast();

    tracker.generateReport();

    return 0;
}
