using System;
using System.Security.Cryptography;

class Program
{
    static void Main()
    {
        Console.OutputEncoding = System.Text.Encoding.UTF8;

        Console.WriteLine("=== Лабораторна робота 1: Генерація випадкових чисел ===\n");

        // --- ЗАДАЧА 1: Псевдовипадкові числа (System.Random) ---
        Console.WriteLine("--- 1. Демонстрація класу System.Random ---");

        // А) Однакове початкове значення (seed = 1234)
        Console.WriteLine("Послідовність 1 з однаковим seed (1234):");
        Random rnd1 = new Random(123456789);
        for (int i = 0; i < 5; i++)
        {
            Console.Write($"{rnd1.Next(1, 7)} ");
        }
        Console.WriteLine();

        Console.WriteLine("Послідовність 2 з тим же seed (1234) — числа повністю збігаються:");
        Random rnd2 = new Random(123456789);
        for (int i = 0; i < 5; i++)
        {
            Console.Write($"{rnd2.Next(1, 7)} ");
        }
        Console.WriteLine("\n");

        // Б) Різні (динамічні) початкові значення (без параметрів)
        Console.WriteLine("Послідовність з динамічним seed (різні результати):");
        Random rndDynamic = new Random();
        for (int i = 0; i < 5; i++)
        {
            Console.Write($"{rndDynamic.Next(1, 100)} ");
        }
        Console.WriteLine("\n");

        Console.WriteLine("\nНатисніть будь-яку клавішу для виходу...");
        Console.ReadKey();
    }
}
