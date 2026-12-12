#include "Core/Core.h"
#include "boost/asio.hpp"
#include "opencv2/opencv.hpp"
#include <thread>
#include <iostream>
#include "ThreadSafeQueue.h"
#include "Data.h"
#include "conio.h"
#include <fstream>
#include <OpencvWindowHandler.h>

using boost::asio::ip::tcp;



enum ECommands
{
	CLEAR,
	CONNECT,
	DISCONNECT,
	RECEIVE_IMAGE,
};


void ConnectAndSendData()
{
	
	
	while (true)
	{
		std::cout << "Waiting for connection...\n";
		std::this_thread::sleep_for(std::chrono::seconds(5));
	}
	
	
	
}

void ProcessImageFromQueue(ThreadSafeQueue<FImageData>& Queue)
{
	OpencvWindowHandler OpenCVWindowHandler = OpencvWindowHandler("Main");

	while (true)
	{
		//Will wait until there is something to pop.
		auto image = Queue.pop();
		std::cout << "RECEIVED IMAGE \n";
		OpenCVWindowHandler.ShowImage(image.Image);
		//std::string name = "image_" + std::to_string(count++) + ".bmp";
		//std::ofstream out(name, std::ios::binary);
		//out.write(reinterpret_cast<const char*>(image.Image.data()), image.Image.size());

	}
	
	return;
}

void Gui(ThreadSafeQueue<ECommands>& Queue)
{
	std::cout << "ENTER A COMMAND \n";

	std::cout << "R - Request Image \n";
	std::cout << "C - Close Connection \n";
	std::cout << "O - Open Connection \n";
	std::cout << "Z - Cancel Previous Commands \n";

	while (true)
	{
		if (_kbhit())
		{
			switch (_getch())
			{
			case 'i':
				std::cout << "CHOOSE IMAGE\n";
				break;
			case 'r':
				std::cout << "REQUESTING IMAGE\n";
				Queue.push(ECommands::RECEIVE_IMAGE);
				break;
			case 'o':
				std::cout << "OPENNING CONNECTION\n";
				Queue.push(ECommands::CONNECT);
				break;
			case 'p':
				std::cout << "PREVIEWING IMAGE\n";
				break;
			case 'c':
				std::cout << "CLOSING CONNECTION\n";
				Queue.push(ECommands::DISCONNECT);
				break;
			case 'k':
				break;
			case 'z':
				Queue.push(ECommands::CLEAR);
				break;
			default:
				break;
			}
		}
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
}



int main()
{
	//Thread 1 - Receive images from connection and add image to queue.
	//Thread 2 - Process images from queue and save locally.
	//Thread 3 - allows users to show images that are locally saved, if none then do nothing.

	
	ThreadSafeQueue<FImageData> dataQueue;
	ThreadSafeQueue<ECommands> commandQueue;

	std::thread processImageThread(ProcessImageFromQueue, std::ref(dataQueue));
	processImageThread.detach();

	std::thread guiThread(Gui, std::ref(commandQueue));
	guiThread.detach();



	boost::asio::io_context io;
	tcp::socket socket(io);
	tcp::resolver resolver(io);

	boost::asio::connect(socket, resolver.resolve("127.0.0.1", "8080"));


	constexpr uint32_t kMaxImageSize = 64 * 1024 * 1024;

	while (true)
	{
		//Server will be sending 4 bytes dedicated to the image data size followed by
		// the image data
		// 
		// 1. Read the 4 bytes to find the image size
		uint32_t netSize = 0;
		boost::system::error_code ec;
		boost::asio::read(socket, boost::asio::buffer(&netSize, sizeof(netSize)), ec);
		if (ec)
		{
			if (ec == boost::asio::error::eof)
				std::cout << "Server closed the connection\n";
			else
				std::cout << "Read failed: " << ec.message() << "\n";
			break;
		}

		uint32_t size = ntohl(netSize);
		if (size == 0 || size > kMaxImageSize)
		{
			std::cout << "Invalid image size: " << size << "\n";
			break;
		}

		// 2. Then read the data size specified by the size in step 1
		std::vector<unsigned char> image(size);
		boost::asio::read(socket, boost::asio::buffer(image), ec);
		if (ec)
		{
			std::cout << "Read failed mid-image: " << ec.message() << "\n";
			break;
		}

		// 3. Save the data queue.
		dataQueue.push(FImageData(image));
		

	}


	

	
}