using System.Security.Cryptography;

namespace Lab5_SymmetricEncryption
{
    public static class SecureRandomGenerator
    {
        public static byte[] GenerateRandomBytes(int length)
        {
            byte[] randomBytes = new byte[length];
            using (var rng = RandomNumberGenerator.Create())
            {
                rng.GetBytes(randomBytes);
            }
            return randomBytes;
        }
    }
}