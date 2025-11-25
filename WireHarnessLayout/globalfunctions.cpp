#include <math.h>
#include <memory>
#include "Vector2D.h"
#include "WireHarnessSegment.h"
#include "globalfunctions.h"

double sigmoid(double t)
{
	return 1.0 / (1.0 + exp(-t));
}

double AverageAdjustment(std::vector<Vector2D> MoveVectorList, double StepSize)
{
	double Energy_sum = 0;
	for (int i = 0; i < MoveVectorList.size(); i++)
	{
		Energy_sum += MoveVectorList[i].length();
	}
	Energy_sum = Energy_sum * StepSize / MoveVectorList.size();
	return Energy_sum;
}

double MaxAdjustment(std::vector<Vector2D> MoveVectorList, double StepSize)
{
	double MaxAdjust = 0;
	for (int i = 0; i < MoveVectorList.size(); i++)
	{
		if (MoveVectorList[i].length() * StepSize > MaxAdjust)
		{
			MaxAdjust = MoveVectorList[i].length() * StepSize;
		}
	}
	return MaxAdjust;
}