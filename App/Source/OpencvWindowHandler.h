#pragma once
#include "opencv2/core.hpp"
class OpencvWindowHandler
{
private:
	cv::String WindowName;
protected:
public:
	OpencvWindowHandler(cv::String Name);
	void ShowImage(const std::vector<unsigned char>& Image) const;
};

