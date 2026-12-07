using System.Security.Cryptography;
using System.Text;

namespace Lab5_SymmetricEncryption
{
    internal class Program
    {
        // ПІДСТАВЛЯЄМО СВІЙ НОМЕР ВАРІАНТА ЗА СПИСКОМ (1..19)
        private const int VariantNumber = 6;

        static void Main(string[] args)
        {
            Console.OutputEncoding = Encoding.UTF8;
            Console.InputEncoding = Encoding.UTF8;

            string originalText = "Конфіденційне повідомлення групи МІТ-21 для лабораторної №5!";
            byte[] originalBytes = Encoding.UTF8.GetBytes(originalText);

            Console.WriteLine($"Вихідний текст: {originalText}\n");
            Console.WriteLine(new string('=', 75));
            Console.WriteLine("ЗАВДАННЯ 1: Випадкова генерація Key та IV (DES, Triple-DES, AES)");
            Console.WriteLine(new string('=', 75));

            // 1. DES: Key = 8 байт (64 біт, ефективних 56), IV = 8 байт (64 біт)
            using (DES des = DES.Create())
            {
                byte[] desKey = SecureRandomGenerator.GenerateRandomBytes(8);
                byte[] desIv = SecureRandomGenerator.GenerateRandomBytes(8);
                RunDemo("DES", des, originalBytes, desKey, desIv);
            }

            // 2. Triple-DES: Key = 24 байти (192 біт, ефективних 168), IV = 8 байт (64 біт)
            using (TripleDES tripleDes = TripleDES.Create())
            {
                byte[] tdesKey = SecureRandomGenerator.GenerateRandomBytes(24);
                byte[] tdesIv = SecureRandomGenerator.GenerateRandomBytes(8);
                RunDemo("Triple-DES", tripleDes, originalBytes, tdesKey, tdesIv);
            }

            // 3. AES: Key = 32 байти (256 біт), IV = 16 байт (128 біт)
            using (Aes aes = Aes.Create())
            {
                byte[] aesKey = SecureRandomGenerator.GenerateRandomBytes(32);
                byte[] aesIv = SecureRandomGenerator.GenerateRandomBytes(16);
                RunDemo("AES-256", aes, originalBytes, aesKey, aesIv);
            }

            Console.WriteLine("\n" + new string('=', 75));
            Console.WriteLine("ЗАВДАННЯ 2: Генерація Key та IV з пароля (Rfc2898DeriveBytes)");
            Console.WriteLine(new string('=', 75));

            Console.Write("Введіть пароль для формування ключа та IV: ");
            string password = Console.ReadLine() ?? "DefaultStrongPass2026!";

            int iterations = VariantNumber * 10_000;
            byte[] salt = SecureRandomGenerator.GenerateRandomBytes(16); // Випадкова "сіль" (16 байт)

            Console.WriteLine($"Номер варіанта: {VariantNumber} | Ітерацій: {iterations}");
            Console.WriteLine($"Згенерована сіль (Base64): {Convert.ToBase64String(salt)}\n");

            // Демонстрація Завдання 2 для всіх трьох алгоритмів:
            using (DES des = DES.Create())
            {
                RunPasswordBasedDemo("DES (PBKDF2)", des, originalBytes, password, salt, iterations, keySize: 8, ivSize: 8);
            }

            using (TripleDES tripleDes = TripleDES.Create())
            {
                RunPasswordBasedDemo("Triple-DES (PBKDF2)", tripleDes, originalBytes, password, salt, iterations, keySize: 24, ivSize: 8);
            }

            using (Aes aes = Aes.Create())
            {
                RunPasswordBasedDemo("AES-256 (PBKDF2)", aes, originalBytes, password, salt, iterations, keySize: 32, ivSize: 16);
            }

            Console.WriteLine("\nНатисніть будь-яку клавішу для виходу...");
            Console.ReadKey();
        }

        private static void RunDemo(string title, SymmetricAlgorithm alg, byte[] data, byte[] key, byte[] iv)
        {
            byte[] encrypted = SymmetricCipherHelper.Encrypt(alg, data, key, iv);
            byte[] decrypted = SymmetricCipherHelper.Decrypt(alg, encrypted, key, iv);
            string decryptedText = Encoding.UTF8.GetString(decrypted);

            Console.WriteLine($"\n--- {title} ---");
            Console.WriteLine($"Key (Base64): {Convert.ToBase64String(key)}");
            Console.WriteLine($"IV  (Base64): {Convert.ToBase64String(iv)}");
            Console.WriteLine($"Зашифровано : {Convert.ToBase64String(encrypted)}");
            Console.WriteLine($"Розшифровано: {decryptedText}");
        }

        private static void RunPasswordBasedDemo(
            string title,
            SymmetricAlgorithm alg,
            byte[] data,
            string password,
            byte[] salt,
            int iterations,
            int keySize,
            int ivSize)
        {
            // Крок 1 (сторона відправника): отримуємо Key та IV з пароля і солі
            byte[] keyEnc, ivEnc;
            using (var pbkdf2 = new Rfc2898DeriveBytes(password, salt, iterations, HashAlgorithmName.SHA256))
            {
                keyEnc = pbkdf2.GetBytes(keySize);
                ivEnc = pbkdf2.GetBytes(ivSize);
            }

            byte[] encrypted = SymmetricCipherHelper.Encrypt(alg, data, keyEnc, ivEnc);

            // Крок 2 (сторона отримувача): повторно генеруємо ті самі Key та IV з того ж пароля, солі та ітерацій
            byte[] keyDec, ivDec;
            using (var pbkdf2 = new Rfc2898DeriveBytes(password, salt, iterations, HashAlgorithmName.SHA256))
            {
                keyDec = pbkdf2.GetBytes(keySize);
                ivDec = pbkdf2.GetBytes(ivSize);
            }

            byte[] decrypted = SymmetricCipherHelper.Decrypt(alg, encrypted, keyDec, ivDec);
            string decryptedText = Encoding.UTF8.GetString(decrypted);

            Console.WriteLine($"\n--- {title} ---");
            Console.WriteLine($"Похідний Key (Base64): {Convert.ToBase64String(keyEnc)}");
            Console.WriteLine($"Похідний IV  (Base64): {Convert.ToBase64String(ivEnc)}");
            Console.WriteLine($"Зашифровано          : {Convert.ToBase64String(encrypted)}");
            Console.WriteLine($"Розшифровано         : {decryptedText}");
        }
    }
}