using LibrarySystem;

Console.WriteLine("========== ИСХОДНЫЕ ДАННЫЕ ==========");

PhysicalBook book1 = new PhysicalBook(1, DateTime.Parse("2024-01-15"), "Просвещение", 350);
PhysicalBook book2 = new PhysicalBook(2, DateTime.Parse("2024-02-20"), "Эксмо", 280);
EBook ebook1 = new EBook(3, DateTime.Parse("2024-03-10"), "PDF", 5.2);
EBook ebook2 = new EBook(4, DateTime.Parse("2024-03-15"), "EPUB", 3.8);

LibraryItem[] items = new LibraryItem[] { book1, book2, ebook1 };
Library<LibraryItem> library = new Library<LibraryItem>(items);

library.PrintAllItems();

Console.WriteLine("\n========== ДЕМОНСТРАЦИЯ ОПЕРАТОРА + (ДОБАВЛЕНИЕ) ==========");

// Добавляем ebook2 через оператор +
Console.WriteLine("Добавляем ebook2 (ID=4) через оператор +:");
library = library + ebook2;

// Добавляем новый предмет через форму "предмет + библиотека"
EBook ebook3 = new EBook(5, DateTime.Now, "MOBI", 4.5);
Console.WriteLine("\nДобавляем ebook3 (ID=5) через форму предмет + библиотека:");
library = ebook3 + library;

Console.WriteLine("\nРезультат после добавлений:");
library.PrintAllItems();

Console.WriteLine("\n========== ДЕМОНСТРАЦИЯ ОПЕРАТОРА - (УДАЛЕНИЕ) ==========");

// Удаляем book2 (ID=2) через оператор - по объекту
Console.WriteLine("Удаляем book2 (ID=2) через оператор -:");
library = library - book2;

// Удаляем предмет по ID (ebook1 с ID=3)
Console.WriteLine("\nУдаляем предмет с ID=3 через оператор - по ID:");
library = library - 3;

Console.WriteLine("\nРезультат после удалений:");
library.PrintAllItems();

Console.WriteLine("\n========== ДЕМОНСТРАЦИЯ МЕТОДА РАСШИРЕНИЯ IsOverdue ==========");

// Сначала выдаём книги (чтобы они стали недоступными)
Console.WriteLine("--- Выдаём книги ---");
library.BorrowItem(book1);  // выдаём book1
var ebookToBorrow = library.FindById(4);  // ebook2
if (ebookToBorrow != null)
    library.BorrowItem(ebookToBorrow);

Console.WriteLine("\n--- Проверка просрочки ---");

// Проверка IsOverdue для book1 (получена 15.01.2024)
Console.WriteLine($"book1 (дата получения: {book1.DateReceived.ToShortDateString()}):");
Console.WriteLine($"  Просрочена на 01.02.2024? {book1.IsOverdue(DateTime.Parse("2024-02-01"))}");
Console.WriteLine($"  Просрочена на 01.03.2024? {book1.IsOverdue(DateTime.Parse("2024-03-01"))}");

// Проверка IsOverdue с текущей датой
Console.WriteLine($"\nbook1 просрочена сегодня? {book1.IsOverdue()}");

// Проверка с кастомным сроком
Console.WriteLine($"\nbook1 просрочена на 01.02.2024 при сроке 30 дней: {book1.IsOverdue(DateTime.Parse("2024-02-01"), 30)}");

Console.WriteLine("\n========== ДЕМОНСТРАЦИЯ МЕТОДА РАСШИРЕНИЯ CountAvailable ==========");

Console.WriteLine($"Количество доступных предметов в библиотеке: {library.CountAvailable()}");

Console.WriteLine("\nДоступные предметы:");
List<LibraryItem> available = library.GetAvailableItems();
foreach (var item in available)
{
    item.PrintInfo();
}

Console.WriteLine("\n========== ФИНАЛЬНОЕ СОСТОЯНИЕ БИБЛИОТЕКИ ==========");
library.PrintAllItems();