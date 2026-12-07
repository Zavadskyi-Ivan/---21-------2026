using System;
using System.Security.Cryptography; // Бібліотека для криптографічних алгоритмів та генерації солі
using System.Text;

class Program
{
    static void Main()
    {
        // Вмикаємо підтримку UTF-8 для коректного відображення української мови в консолі
        Console.OutputEncoding = Encoding.UTF8;

        Console.WriteLine("=== ЛАБОРАТОРНА РОБОТА №3: Хешування паролів із сіллю (Salt) ===\n");

        // --- 1. ДЕМОНСТРАЦІЯ ПРОБЛЕМИ: Хешування БЕЗ солі ---
        Console.WriteLine("--- 1. Хешування без солі (Проблема однакових хешів) ---");
        string password1 = "Secret123!";
        string password2 = "Secret123!";

        string hashNoSalt1 = ComputeHashNoSalt(password1);
        string hashNoSalt2 = ComputeHashNoSalt(password2);

        Console.WriteLine($"Користувач A (пароль '{password1}'): {hashNoSalt1}");
        Console.WriteLine($"Користувач B (пароль '{password2}'): {hashNoSalt2}");
        Console.WriteLine("Висновок: Однакові паролі мають однакові хеші. Це робить їх вразливими до атаки за допомогою радужних таблиць (Rainbow Tables)!\n");

        // --- 2. ГЕНЕРАЦІЯ СОЛІ ТА ХЕШУВАННЯ З СІЛЛЮ ---
        Console.WriteLine("--- 2. Хешування З сіллю (Захист від радужних таблиць) ---");

        // Генеруємо унікальну сіль для користувача A (16 байтів)
        byte[] saltA = GenerateSalt(16);
        string hashSaltA = HashPasswordWithSalt(password1, saltA);

        // Генеруємо унікальну сіль для користувача B (16 байтів)
        byte[] saltB = GenerateSalt(16);
        string hashSaltB = HashPasswordWithSalt(password2, saltB);

        Console.WriteLine($"Користувач A | Сіль: {Convert.ToBase64String(saltA)} | Хеш: {hashSaltA}");
        Console.WriteLine($"Користувач B | Сіль: {Convert.ToBase64String(saltB)} | Хеш: {hashSaltB}");
        Console.WriteLine("Висновок: Завдяки унікальній солі однакові паролі отримують абсолютно різні хеші!\n");

        // --- 3. ПЕРЕВІРКА ПАРОЛЯ ПРИ АВТЕНТИФІКАЦІЇ ---
        Console.WriteLine("--- 3. Перевірка введення пароля (Автентифікація) ---");

        string inputCorrect = "Secret123!";
        string inputWrong = "WrongPassword";

        bool isCorrectValid = VerifyPassword(inputCorrect, hashSaltA, saltA);
        bool isWrongValid = VerifyPassword(inputWrong, hashSaltA, saltA);

        Console.WriteLine($"Перевірка правильного пароля ('{inputCorrect}'): {(isCorrectValid ? "УСПІШНО (Пароль вірний)" : "ПОМИЛКА")}");
        Console.WriteLine($"Перевірка неправильного пароля ('{inputWrong}'): {(isWrongValid ? "УСПІШНО" : "ПОМИЛКА (Пароль невірний)")}\n");

        Console.WriteLine("Натисніть Enter для завершення...");
        Console.ReadLine();
    }

    // Метод хешування без солі (для демонстрації уразливості)
    static string ComputeHashNoSalt(string password)
    {
        using (SHA256 sha256 = SHA256.Create())
        {
            byte[] bytes = Encoding.UTF8.GetBytes(password);
            byte[] hash = sha256.ComputeHash(bytes);
            return Convert.ToBase64String(hash);
        }
    }

    // Метод генерації криптографічно стійкої солі
    static byte[] GenerateSalt(int sizeInBytes = 16)
    {
        byte[] salt = new byte[sizeInBytes];
        // Заповнюємо масив байтів випадковими криптографічно стійкими значеннями
        using (RandomNumberGenerator rng = RandomNumberGenerator.Create())
        {
            rng.GetBytes(salt);
        }
        return salt;
    }

    // Метод хешування пароля із сіллю за допомогою стандартного алгоритму PBKDF2 (Rfc2898DeriveBytes)
    static string HashPasswordWithSalt(string password, byte[] salt)
    {
        // Використовуємо PBKDF2 з 100 000 ітерацій та SHA-256 для сповільнення перебору (брутфорсу)
        using (var pbkdf2 = new Rfc2898DeriveBytes(password, salt, 100000, HashAlgorithmName.SHA256))
        {
            byte[] hash = pbkdf2.GetBytes(32); // Отримуємо 32 байти (256 біт) хешу
            return Convert.ToBase64String(hash);
        }
    }

    // Метод перевірки введеного пароля при вході користувача
    static bool VerifyPassword(string inputPassword, string storedHash, byte[] storedSalt)
    {
        // Обчислюємо хеш для введеного пароля, використовуючи ту саму сіль зі сховища/бази даних
        string computedHash = HashPasswordWithSalt(inputPassword, storedSalt);

        // Порівнюємо отриманий хеш із збереженим
        return computedHash == storedHash;
    }
}