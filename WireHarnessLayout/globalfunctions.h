#pragma once
#include <memory>
#include <vector>
#include "Vector2D.h"
#include "Point2D.h"
#include "WireHarnessSegment.h"

#define PI 3.1415926

double sigmoid(double t);

double AverageAdjustment(std::vector<Vector2D> MoveVectorList, double StepSize);

double MaxAdjustment(std::vector<Vector2D> MoveVectorList, double StepSize);

