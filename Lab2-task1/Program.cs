using System;
using System.Linq;
using System.Security.Cryptography;
using System.Text;

class Program
{
    static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;

        // Завдання 1: Обчислення хеш-кодів за всіма відомими алгоритмами
        Console.WriteLine("=== Завдання 1: Обчислення хеш-кодів ===");
        string data1 = "Криптографія";
        string data2 = "криптографія"; // Змінено лише одну літеру для демонстрації лавинного ефекту

        ComputeHashes(data1);
        ComputeHashes(data2);

        // Завдання 2: Відновлення пароля з MD5 (брутфорс)
        Console.WriteLine("\n=== Завдання 2: Відновлення пароля ===");
        CrackPassword();

        // Завдання 3: HMAC автентифікація повідомлення
        Console.WriteLine("\n=== Завдання 3: HMAC ===");
        HmacDemo();

        Console.ReadLine();
    }

    // --- Методи для Завдання 1 ---
    static void ComputeHashes(string input)
    {
        Console.WriteLine($"\nДані: '{input}'");
        byte[] bytes = Encoding.UTF8.GetBytes(input);

        using (MD5 md5 = MD5.Create())
            PrintHash("MD5", md5.ComputeHash(bytes));

        using (SHA1 sha1 = SHA1.Create())
            PrintHash("SHA1", sha1.ComputeHash(bytes));

        using (SHA256 sha256 = SHA256.Create())
            PrintHash("SHA256", sha256.ComputeHash(bytes));

        using (SHA512 sha512 = SHA512.Create())
            PrintHash("SHA512", sha512.ComputeHash(bytes));
    }

    static void PrintHash(string name, byte[] hash)
    {
        string hexHash = BitConverter.ToString(hash).Replace("-", "").ToLower();
        Console.WriteLine($"{name,-7} ({hash.Length * 8,3} біт): {hexHash}");
    }

    // --- Метод для Завдання 2 ---
    static void CrackPassword()
    {
        string targetGuidStr = "{db93c299-351e-79f3-0bfc-a6424576a5a8}";
        Console.WriteLine($"Шукаємо пароль для хешу: {targetGuidStr}");
        Console.WriteLine("Починаємо перебір 8-значних цифрових паролів (це може зайняти кілька секунд)...");

        using (MD5 md5 = MD5.Create())
        {
            // Перебираємо всі комбінації від 00000000 до 99999999
            for (int i = 0; i <= 99999999; i++)
            {
                // Форматуємо число як рядок із 8 символів (додаємо нулі на початку)
                string password = i.ToString("D8");
                byte[] hash = md5.ComputeHash(Encoding.UTF8.GetBytes(password));

                // Відповідь на 5-те контрольне питання: MD5 ідеально лягає в структуру GUID (обидва 16 байт)
                Guid hashGuid = new Guid(hash);

                // "B" форматує GUID з фігурними дужками { ... }
                if (hashGuid.ToString("B").ToLower() == targetGuidStr.ToLower())
                {
                    Console.WriteLine($"[+] УСПІХ! Пароль знайдено: {password}");
                    return;
                }
            }
        }
        Console.WriteLine("[-] Пароль не знайдено.");
    }

    // --- Методи для Завдання 3 ---
    static void HmacDemo()
    {
        string message = "Затвердити переказ на 1000 доларів";

        // Генеруємо випадковий секретний ключ для HMAC (спільний секрет відправника і одержувача)
        byte[] secretKey = new byte[32];
        using (var rng = new RNGCryptoServiceProvider()) rng.GetBytes(secretKey);

        // 1. Відправник обчислює HMAC повідомлення
        byte[] originalMac = GenerateHmac(message, secretKey);
        Console.WriteLine($"Оригінальне повідомлення: {message}");
        Console.WriteLine($"HMAC: {BitConverter.ToString(originalMac).Replace("-", "")}");

        // 2. Одержувач перевіряє автентичність (без змін)
        bool isValid = VerifyHmac(message, originalMac, secretKey);
        Console.WriteLine($"Перевірка оригінального повідомлення: {(isValid ? "Успішна" : "Помилка")}");

        // 3. Зловмисник змінює повідомлення
        string tamperedMessage = "Затвердити переказ на 9000 доларів";
        bool isTamperedValid = VerifyHmac(tamperedMessage, originalMac, secretKey);
        Console.WriteLine($"Перевірка зміненого повідомлення: {(isTamperedValid ? "Успішна (Критична помилка!)" : "Помилка. Цілісність порушено!")}");
    }

    static byte[] GenerateHmac(string message, byte[] key)
    {
        using (HMACSHA256 hmac = new HMACSHA256(key))
        {
            return hmac.ComputeHash(Encoding.UTF8.GetBytes(message));
        }
    }

    static bool VerifyHmac(string message, byte[] mac, byte[] key)
    {
        byte[] computedMac = GenerateHmac(message, key);
        return mac.SequenceEqual(computedMac);
    }
}