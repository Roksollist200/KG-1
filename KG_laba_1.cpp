// KG_laba_1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include "include/Image.h"
#include <cmath>
#include<iostream>


Image LaplaceOperator(const Image& inputImage);
Image RobertsOpertor(const Image& inputImage);
Image SobelOperator(const Image& inputImage);
//Image MeanFilter3x3_underKoef(const Image& inputImage);
//Image MeanFilter3x3(const Image& inputImage);
//Image MedianFilter3x3(const Image& inputImage);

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
	Image roberts1 = RobertsOpertor(inputImage);
	roberts1.isWrite("cat_roberts.png");
	Image sobel1 = SobelOperator(inputImage);
	sobel1.isWrite("cat_sobel.png");
	

	Image inputImage1("D:/Users/Regina.LAPTOP-SKUQG7FJ/source/repos/KG_laba_1/assets/Marsi.png");
	Image roberts = RobertsOpertor(inputImage1);
	Image laplace1 = LaplaceOperator(inputImage1);
	roberts.isWrite("Marsi_roberts.png");
	laplace1.isWrite("Marsi_laplacian8.png");
	Image sobel = SobelOperator(inputImage1);
	sobel.isWrite("Marsi_sobel.png");

	Image inputImage2("D:/Users/Regina.LAPTOP-SKUQG7FJ/source/repos/KG_laba_1/assets/d_1.png");
	Image roberts3 = RobertsOpertor(inputImage2);
	Image laplace3 = LaplaceOperator(inputImage2);
	roberts3.isWrite("build_roberts.png");
	laplace3.isWrite("build_laplacian8.png");
	Image sobel3 = SobelOperator(inputImage2);
	sobel3.isWrite("biild1_sobel.png");

	/*Image noiseImage("D:/gaus.png");
	Image mean = MeanFilter3x3(noiseImage);
	mean.isWrite("unNoisedImage.png");
	Image mean1 = MeanFilter3x3(noiseImage);
	mean1.isWrite("unNoisedImage1.png");
	Image noiseImage1("D:/gaus2.png");
	Image median = MedianFilter3x3(noiseImage1);
	median.isWrite("MedianFilter.png")*/;








}

Image LaplaceOperator(const Image& inputImage) {
	int width = inputImage.width();
	int height = inputImage.height();
	int nChannels = inputImage.nChannels();
	Image outputImage(width, height, nChannels);

	if (width <= 0 || height <= 0) {
		return Image();
	}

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
	
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {

		// Обработка границ
			if (x == 0 || y == 0 || x == width - 1 || y == height - 1) {
				outputImage.setColor(x, y, 0, 0, 0);
				continue;
			}
			int sum = 0;

			for (int ky = -1; ky <= 1; ++ky) {
				for (int kx = -1; kx <= 1; ++kx) {
					int r, g, b;
					inputImage.getColor(x + kx, y + ky, r, g, b);

					
					int gray = (299 * r + 587 * g + 114 * b) / 1000;

					sum += gray * kernel[ky + 1][kx + 1];
				}
			}

			int value = abs(sum);
			if (value > 255) value = 255;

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
			gray0 = (299 * r + 587 * g + 114 * b) / 1000;

			inputImage.getColor(x + 1, y, r, g, b);
			gray1 = (299 * r + 587 * g + 114 * b) / 1000;

			inputImage.getColor(x, y + 1, r, g, b);
			gray2 = (299 * r + 587 * g + 114 * b) / 1000;

			inputImage.getColor(x + 1, y + 1, r, g, b);
			gray3 = (299 * r + 587 * g + 114 * b) / 1000;

			int kernel_sum_x = gray0 * kernel_x[0][0] + gray1 * kernel_x[0][1] +
				gray2 * kernel_x[1][0] + gray3 * kernel_x[1][1];
			int kernel_sum_y = gray0 * kernel_y[0][0] + gray1 * kernel_y[0][1] +
				gray2 * kernel_y[1][0] + gray3 * kernel_y[1][1];

			//Модуль градиента
			int value = static_cast<int>(sqrt(kernel_sum_x * kernel_sum_x + kernel_sum_y * kernel_sum_y));
			if (value > 255)
			{
				value = 255;
			}
			else if (value < 0) {
				value = 0;
			}
			outputImage.setColor(x, y, value, value, value);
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
					int gray =  (299 * r + 587 * g + 114 * b) / 1000;
					grad_x += gray * kernel_x[ky + 1][kx + 1];
					gras_y += gray * kernel_y[ky + 1][kx + 1];
				}
			}
			int value = static_cast<int>(sqrt(grad_x * grad_x + gras_y * gras_y));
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


////Image MeanFilter3x3(const Image& inputImage) {
////	int width = inputImage.width();
////	int height = inputImage.height();
////	int nChannels = inputImage.nChannels();
////
////	Image outputImage(width, height, nChannels);
////
////	// Проходим по изображению, кроме границы
////	for (int y = 1; y < height - 1; ++y) {
////		for (int x = 1; x < width - 1; ++x) {
////
////			int sumR = 0;
////			int sumG = 0;
////			int sumB = 0;
////
////			// Маска 3×3 усреднения
////			// 1 1 1
////			// 1 1 1  × (1/9)
////			// 1 1 1
////			for (int ky = -1; ky <= 1; ++ky) {
////				for (int kx = -1; kx <= 1; ++kx) {
////
////					int r, g, b;
////					inputImage.getColor(x + kx, y + ky, r, g, b);
////
////					// Складываем значения каждого канала отдельно
////					sumR += r;
////					sumG += g;
////					sumB += b;
////				}
////			}
////
////			// Среднее значение каждого канала
////			int outR = sumR / 9;
////			int outG = sumG / 9;
////			int outB = sumB / 9;
////
////			// Ограничиваем диапазон
////			if (outR > 255) outR = 255;
////			if (outG > 255) outG = 255;
////			if (outB > 255) outB = 255;
////
////			if (outR < 0) outR = 0;
////			if (outG < 0) outG = 0;
////			if (outB < 0) outB = 0;
////
////			// Записываем полноценный цветной пиксель
////			outputImage.setColor(x, y, outR, outG, outB);
////		}
////	}
////
////	return outputImage;
////}
////Image MeanFilter3x3_underKoef(const Image& inputImage) {
////	int width = inputImage.width();
////	int height = inputImage.height();
////	int nChannels = inputImage.nChannels();
////
////	Image outputImage(width, height, nChannels);
////
////	// Проходим по изображению, кроме границы
////	for (int y = 1; y < height - 1; ++y) {
////		for (int x = 1; x < width - 1; ++x) {
////
////			int sumR = 0;
////			int sumG = 0;
////			int sumB = 0;
////
////			// Взвешенная маска (гауссово размытие 3x3)
////			// 1 2 1
////			// 2 4 2   * (1/16)
////			// 1 2 1
////			static const int kernel[3][3] = {
////				{1, 2, 1},
////				{2, 4, 2},
////				{1, 2, 1}
////			};
////
////			// Сумма весов = 16
////			const int KERNEL_SUM = 16;
////
////			for (int ky = -1; ky <= 1; ++ky) {
////				for (int kx = -1; kx <= 1; ++kx) {
////
////					int r, g, b;
////					inputImage.getColor(x + kx, y + ky, r, g, b);
////
////					int weight = kernel[ky + 1][kx + 1];  // вес маски
////
////					sumR += r * weight;
////					sumG += g * weight;
////					sumB += b * weight;
////				}
////			}
////
////			// Делим на сумму весов маски
////			int outR = sumR / KERNEL_SUM;
////			int outG = sumG / KERNEL_SUM;
////			int outB = sumB / KERNEL_SUM;
////
////			// Ограничение диапазона [0..255]
////			outR = std::min(255, std::max(0, outR));
////			outG = std::min(255, std::max(0, outG));
////			outB = std::min(255, std::max(0, outB));
////
////			// Записываем полноценный цветной пиксель
////			outputImage.setColor(x, y, outR, outG, outB);
////		}
////	}
////
////	return outputImage;
////}
////
////
////
////
////Image MedianFilter3x3(const Image& inputImage) {
////	int width = inputImage.width();
////	int height = inputImage.height();
////	int nChannels = inputImage.nChannels();
////
////	Image outputImage(width, height, nChannels);
////
////	for (int y = 1; y < height - 1; ++y) {
////		for (int x = 1; x < width - 1; ++x) {
////
////			int arrR[9];
////			int arrG[9];
////			int arrB[9];
////
////			int idx = 0;
////
////			// Собираем значения пикселей в 3×3 окне
////			for (int ky = -1; ky <= 1; ++ky) {
////				for (int kx = -1; kx <= 1; ++kx) {
////
////					int r, g, b;
////					inputImage.getColor(x + kx, y + ky, r, g, b);
////
////					arrR[idx] = r;
////					arrG[idx] = g;
////					arrB[idx] = b;
////
////					idx++;
////				}
////			}
////
////			// ❗ Простая пузырьковая сортировка без векторов
////			for (int i = 0; i < 9; i++) {
////				for (int j = i + 1; j < 9; j++) {
////
////					if (arrR[j] < arrR[i]) std::swap(arrR[i], arrR[j]);
////					if (arrG[j] < arrG[i]) std::swap(arrG[i], arrG[j]);
////					if (arrB[j] < arrB[i]) std::swap(arrB[i], arrB[j]);
////				}
////			}
////
////			// Медиана (середина массива после сортировки)
////			int medianR = arrR[4];
////			int medianG = arrG[4];
////			int medianB = arrB[4];
////
////			outputImage.setColor(x, y, medianR, medianG, medianB);
////		}
////	}
////
////	return outputImage;
////}
// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
