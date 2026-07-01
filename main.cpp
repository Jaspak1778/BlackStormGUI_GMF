#include <iostream>
#include <windows.h>
#include <lowlevelmonitorconfigurationapi.h> 

#pragma comment(lib, "Dxva2.lib")

int main() 
{
	HWND hwnd = GetDesktopWindow();
	HMONITOR hMonitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY);

	DWORD numPhysicalMonitors;
	if (GetNumberOfPhysicalMonitorsFromHMONITOR(hMonitor, &numPhysicalMonitors)) 
	{
		LPPHYSICAL_MONITOR pPhysicalMonitors = new PHYSICAL_MONITOR[numPhysicalMonitors];

		if (GetPhysicalMonitorsFromHMONITOR(hMonitor, numPhysicalMonitors, pPhysicalMonitors)) 
		{
			HANDLE hPhysicalMonitor = pPhysicalMonitors[0].hPhysicalMonitor;
			std::cout << "Attempting to change configuration trough VCP" << std::endl;

			if (SetVCPFeature(hPhysicalMonitor, 0x12, 50))
			{
				std::cout << "Contrast set to 50" << std::endl;
			}

			BYTE uusiVariTila = 6;
			if (SetVCPFeature(hPhysicalMonitor, 0x14, uusiVariTila))
			{
				std::cout << "Colorspace changed to" << (int)uusiVariTila << "!" << std::endl;
			}
			else
			{
				std::cout << "Couldn't change the Colorspace" << std::endl;
			}

			DestroyPhysicalMonitors(numPhysicalMonitors, pPhysicalMonitors);
		}
		delete[] pPhysicalMonitors;
	}
	return 0;

}