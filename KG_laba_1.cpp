// KG_laba_1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include "include/Image.h"
#include <cmath>
#include<iostream>


Image LaplaceOperator(const Image& inputImage);
Image RobertsOpertor(const Image& inputImage);
Image SobelOperator(const Image& inputImage);

int main()
{
	//int kernel[3][3] = {
	//	{ 1,  1, 1 },
	//	{ 1, -8, 1 },
	//	{ 1,  1, 1 }
	//};
	Image inputImage("D:/Users/Regina.LAPTOP-SKUQG7FJ/source/repos/KG_laba_1/assets/test.png");
	Image laplace = LaplaceOperator(inputImage);
	laplace.isWrite("cat_laplacian_4.png");
	Image inputImage1("D:/Users/Regina.LAPTOP-SKUQG7FJ/source/repos/KG_laba_1/assets/Marsi.png");
	Image roberts = RobertsOpertor(inputImage1);
	Image laplace1 = LaplaceOperator(inputImage1);
	roberts.isWrite("Marsi_roberts.png");
	laplace1.isWrite("Marsi_laplacian8.png");
	Image sobel = SobelOperator(inputImage1);
	sobel.isWrite("Marsi_sobel.png");

}

Image LaplaceOperator(const Image& inputImage) {
	int width = inputImage.width();
	int height = inputImage.height();
	int nChannels = inputImage.nChannels();
	Image outputImage(width, height, nChannels);
	//Ядро Лапласа 8 соседей более жирный контур
	int kernel[3][3] = {
		{ 1,  1, 1 },
		{ 1, -8, 1 },
		{ 1,  1, 1 }
	};
	//4 cоседа тонкие конутры
	/*int kernel[3][3] = {
	{0,  1,  0 },
	{1, -4,  1 },
	{0,  1,  0 }
	};*/
	//int kernel[3][3];
	for (int y = 1; y < height - 1; ++y) {
		for (int x = 1; x < width - 1; ++x) {
			int sum = 0;
			for (int ky = -1; ky <= 1; ++ky) {
				for (int kx = -1; kx <= 1; ++kx) {
					int r, g, b;
					inputImage.getColor(x + kx, y + ky, r, g, b);
					int gray = static_cast<int>(0.299 * r + 0.587 * g + 0.114 * b);
					sum += gray * kernel[ky + 1][kx + 1];
				}
			}

			// Ограничиваем результат
			int value = std::abs(sum);
			if (value > 255) value = 255;

			// Записываем серое значение
			outputImage.setColor(x, y, value, value, value);
		}
	}

	return outputImage;
}

Image RobertsOpertor(const Image& inputImage) {
	int width = inputImage.width();
	int height = inputImage.height();
	int nChannels = inputImage.nChannels();
	Image outputImage(width, height, nChannels);

	//Маски опреатора Робертса
	int kernel_x[2][2] = {
	   {-1,0},
	   {0,1}
	};
	int kernel_y[2][2] = {
		{0,-1},
		{1,0}
	};
	
	for (int y = 1; y < height - 1; ++y) {
		for (int x = 1; x < width - 1; ++x) {
			int r, g, b; //Для получения значения серого в в4-ч соседних пискселях
			int gray0, gray1, gray2, gray3; //Значения серого в соседних пикселях
			inputImage.getColor(x, y, r, g, b);
			gray0 = static_cast<int>(0.299 * r + 0.587 * g + 0.114 * b);

			inputImage.getColor(x + 1, y, r, g, b);
			gray1 = static_cast<int>(0.299 * r + 0.587 * g + 0.114 * b);

			inputImage.getColor(x, y + 1, r, g, b);
			gray2 = static_cast<int>(0.299 * r + 0.587 * g + 0.114 * b);

			inputImage.getColor(x + 1, y + 1, r, g, b);
			gray3 = static_cast<int>(0.299 * r + 0.587 * g + 0.114 * b);

			int kernel_sum_x = gray0 * kernel_x[0][0] + gray1 * kernel_x[0][1] +
				gray2 * kernel_x[1][0] + gray3 * kernel_x[1][1];
			int kernel_sum_y = gray0 * kernel_y[0][0] + gray1 * kernel_y[0][1] +
				gray2 * kernel_y[1][0] + gray3 * kernel_y[1][1];

			//Модуль градиента
			int value = static_cast<int>(std::sqrt(kernel_sum_x * kernel_sum_x + kernel_sum_y * kernel_sum_y));
			if (value > 255)
			{
				value = 255;
			}
			else if (value < 0) {
				value = 0;
			}
			outputImage.setColor(x, y, value, value, value)
		}
	}
	return outputImage;
}

Image SobelOperator(const Image& inputImage) {
	int width = inputImage.width();
	int height = inputImage.height();
	int nChannels = inputImage.nChannels();
	Image outputImage(width, height, nChannels);
	
	int kernel_x[3][3] = {
		{-1,-2, -1},
		{0, 0, 0},
		{ 1, 2, 1}
	};
	int kernel_y[3][3] = {
		{-1, 0, 1 },
		{ -2, 0, 2 },
		{-1, 0, 1}
	};
	for (int y = 1; y < height - 1; ++y) {
		for (int x = 1; x < width - 1; ++x)
		{
			int grad_x = 0;
			int gras_y = 0;
			//свертка
			for (int ky = -1; ky <= 1; ++ky) {
				for (int kx = -1; kx <= 1; ++kx) {
					int r, g, b;
					inputImage.getColor(x + kx, y + ky, r, g, b);

					//Преобразование в оттенки серого
					int gray = static_cast<int>(0.299 * r + 0.587 * g + 0.114 * b);
					grad_x += gray * kernel_x[ky + 1][kx + 1];
					gras_y += gray * kernel_y[ky + 1][kx + 1];
				}
			}
			int value = static_cast<int>(std::sqrt(grad_x * grad_x + gras_y * gras_y));
			if (value > 255) {
				value = 255;
			}
			
			if (value < 0) {
				value = 0;
			}
			outputImage.setColor(x, y, value, value, value);

		}
	}
	return outputImage;


}



// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
