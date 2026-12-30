#include "app.h"

int main()
{
    App app;
    if (!app.Start()) return 1;
    app.Run();
}
