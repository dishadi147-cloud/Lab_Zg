using System;

namespace ConsoleApp2
{
    class Program
    {
        static void Main(string[] args)
        {
 
            MediaItem[] mediaLibrary = new MediaItem[3];

            mediaLibrary[0] = new Song("Bohemian Rhapsody", "Queen", 1975, "Freddie Mercury", 354);
            mediaLibrary[1] = new Movie("Inception", "Christopher Nolan", 2010, "Christopher Nolan", 8.8);
            mediaLibrary[2] = new Podcast("Tech Talk", "John Doe", 2023, "Jane Smith", 42);

            foreach (MediaItem item in mediaLibrary)
            {
                item.PrintInfo();
                item.Play();
                Console.WriteLine();
            }
        }
    }
}
