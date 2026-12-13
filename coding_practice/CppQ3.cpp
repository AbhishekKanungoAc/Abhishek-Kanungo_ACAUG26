#include <iostream>
#include <iomanip>
using namespace std;

class Temperature
{
private:
    double celsius;

public:
    Temperature(double value)
    {
        celsius = value;
    }

    double toFahrenheit() const
    {
        return (celsius * 9.0 / 5.0) + 32;
    }

    double toKelvin() const
    {
        return celsius + 273.15;
    }

    void displayAll() const
    {
        cout << fixed << setprecision(2);

        cout << "Temperature: "
             << celsius << "°C = "
             << toFahrenheit() << "°F = "
             << toKelvin() << "K"
             << endl;
    }
};

int main()
{
    for (int i = 1; i <= 3; i++)
    {
        double value;

        cout << "Enter temperature in Celsius: ";
        cin >> value;

        if (value < -273.15)
        {
            cout << "ERROR: Temperature below absolute zero (-273.15°C)"
                 << endl;
            continue;
        }

        Temperature temp(value);
        temp.displayAll();
    }

    return 0;
}