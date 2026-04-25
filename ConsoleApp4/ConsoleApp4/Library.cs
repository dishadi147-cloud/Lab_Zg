using System;
using System.Collections.Generic;
using System.Linq;

namespace LibrarySystem
{
    public class Library<T> where T : LibraryItem
    {
        private List<T> _items = new List<T>();

        public Library(IEnumerable<T>? items = null)
        {
            if (items != null)
                _items.AddRange(items);
        }

        public void AddItem(T item)
        {
            _items.Add(item);
        }

        public void BorrowItem(T item)
        {
            item.Borrow();
        }

        public List<T> GetAvailableItems()
        {
            return _items.Where(item => item.IsAvailable).ToList();
        }

        public void PrintAllItems()
        {
            Console.WriteLine($"Всего создано предметов: {LibraryItem.TotalCount}");
            Console.WriteLine("Список предметов в библиотеке:");
            foreach (var item in _items)
            {
                item.PrintInfo();
            }
        }

        public T? FindById(int id)
        {
            return _items.FirstOrDefault(item => item.Id == id);
        }

        // ============================================================
        // ДОБАВЛЕННЫЙ МЕТОД: RemoveItem (нужен для оператора -)
        // ============================================================

        public bool RemoveItem(T item)
        {
            return _items.Remove(item);
        }

        // ============================================================
        // ПЕРЕГРУЗКА ОПЕРАТОРА + (ДОБАВЛЕНИЕ ПРЕДМЕТА)
        // ============================================================

        /// <summary>
        /// Оператор +: добавляет предмет в библиотеку
        /// </summary>
        public static Library<T> operator +(Library<T> library, T item)
        {
            // Создаём новую библиотеку с копией всех элементов
            Library<T> newLibrary = new Library<T>(library._items);

            // Добавляем новый предмет
            newLibrary.AddItem(item);

            Console.WriteLine($"[+] Предмет ID={item.Id} добавлен в библиотеку");
            return newLibrary;
        }

        /// <summary>
        /// Оператор +: порядок не важен (предмет + библиотека)
        /// </summary>
        public static Library<T> operator +(T item, Library<T> library)
        {
            return library + item;
        }

        // ============================================================
        // ПЕРЕГРУЗКА ОПЕРАТОРА - (УДАЛЕНИЕ ПРЕДМЕТА)
        // ============================================================

        /// <summary>
        /// Оператор -: удаляет предмет из библиотеки
        /// </summary>
        public static Library<T> operator -(Library<T> library, T item)
        {
            // Создаём новую библиотеку с копией всех элементов
            Library<T> newLibrary = new Library<T>(library._items);

            // Удаляем предмет
            bool removed = newLibrary.RemoveItem(item);

            if (removed)
                Console.WriteLine($"[-] Предмет ID={item.Id} удалён из библиотеки");
            else
                Console.WriteLine($"[-] Предмет ID={item.Id} не найден");

            return newLibrary;
        }

        /// <summary>
        /// Оператор -: удаляет предмет по ID
        /// </summary>
        public static Library<T> operator -(Library<T> library, int id)
        {
            Library<T> newLibrary = new Library<T>(library._items);

            // Находим и удаляем предмет по ID
            T? itemToRemove = newLibrary.FindById(id);
            if (itemToRemove != null)
            {
                newLibrary.RemoveItem(itemToRemove);
                Console.WriteLine($"[-] Предмет с ID={id} удалён из библиотеки");
            }
            else
            {
                Console.WriteLine($"[-] Предмет с ID={id} не найден");
            }

            return newLibrary;
        }
    }
}