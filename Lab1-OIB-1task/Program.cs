using System.Security.Cryptography;

Console.WriteLine("--- 2. Криптографічно стійка генерація (RNGCryptoServiceProvider) ---");

int length = 16; // довжина масиву байтів
byte[] randomNumber = new byte[length];

// Робимо кілька послідовних спроб для порівняння
using (var rndCrypto = new RNGCryptoServiceProvider())
{
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        rndCrypto.GetBytes(randomNumber);
        string base64Result = Convert.ToBase64String(randomNumber);
        Console.WriteLine($"Спроба {attempt}: {base64Result}");
    }
}

Console.WriteLine("\nНатисніть будь-яку клавішу для виходу...");
Console.ReadKey();