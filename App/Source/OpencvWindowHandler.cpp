#include "OpencvWindowHandler.h"
#include <opencv2/highgui.hpp>


OpencvWindowHandler::OpencvWindowHandler(cv::String Name)
{
	WindowName = Name;
	cv::namedWindow(WindowName, cv::WINDOW_NORMAL);
}

void OpencvWindowHandler::ShowImage(const std::vector<unsigned char>& Image) const
{
	cv::Mat Decoded = cv::imdecode(Image, cv::IMREAD_COLOR);
	if (Decoded.empty()) return;
	cv::imshow(WindowName, Decoded);
	cv::waitKey(1);
}
