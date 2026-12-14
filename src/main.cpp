#include "Application.h"

int main()
{
	try
	{
		Application app;
		app.run();
	}
	catch (std::exception& e)
	{
		std::cerr << "EXCEPTION: " << e.what();
	}	
}
