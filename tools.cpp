#include "tools.hpp"

namespace S
{

  const std::vector<std::vector<int>> black_white(
      const std::vector<std::string> &vetnom)
  {
    for (auto it = vetnom.begin(), end = vetnom.end(); it != end; ++it)
    {
      std::vector<int> vettore;
      sf::Texture texture;
      // if image bool is false (image not uploaded correctly)
      // (!false=true) exception is thrown
      if (!texture.loadFromFile("images/" + *it)) // uploading texture
      {
        throw std::runtime_error("Errore: impossibile caricare l'immagine");
      };

      sf::Sprite sprite(texture); // creating a sprite
      sf::Vector2u size = texture.getSize();
      sprite.scale(
          {64.f / size.x, 64.f / size.y}); // sprite conversion factor

      sf::Vector2f scale = sprite.getScale(); // redimensioning the sprite
      sf::RenderTexture rendtex;              // creating a rendertexture
      rendtex.create(64, 64);                 // setting  rendertexture dimensions
      rendtex.draw(sprite);                   // drawing the sprite on the rendertexture
      rendtex.display();
      sf::Texture modifiedtexture =
          rendtex.getTexture(); // getting texture out of rendtex

      sf::Image imago =
          modifiedtexture.copyToImage(); // creating the image

      unsigned int width = imago.getSize().x;
      unsigned int height = imago.getSize().y;

      vettore.clear();
      for (unsigned int y = 0; y < height;
           ++y)
      {
        for (unsigned int x = 0; x < width; ++x)
        {
          sf::Color colore = imago.getPixel(x, y);
          double mean =
              (static_cast<double>(colore.r) + static_cast<double>(colore.g) +
               static_cast<double>(colore.b)) /
              3;
          if (mean <= 127) // thresholding method
          {
            imago.setPixel(x, y, sf::Color::Black);
          }
          else
          {
            imago.setPixel(x, y, sf::Color::White);
          }
          sf::Color colorbw = imago.getPixel(x, y);
          int k;
          k = +1;
          int l;
          l = -1;

          if (colorbw.r > 0) // choosing red component ( but works fine also with the others)
          {
            vettore.push_back(k);
          }
          else
          {
            vettore.push_back(l);
          }
        }
      };
      vetpat.push_back(vettore);
    }
    return vetpat;
  }

  int random(int range)
  {
    std::uniform_int_distribution<int> distribution{0, range};
    static std::random_device r;
    static std::default_random_engine eng{r()};
    return distribution(eng);
  }

  std::vector<int> corruptrandomly(std::vector<int> &to_be_corrupted)
  {
    std::vector<int> to_be_changed;

    for (auto i = 0; i <= 1000;
         ++i) // choosing the number of pixels being changed
    {
      to_be_changed.push_back(random(4095));
    }

    for (int idx : to_be_changed)
    {
      if (to_be_corrupted[idx] == 1)
      {
        to_be_corrupted[idx] = -1;
      }
      else
      {
        to_be_corrupted[idx] = 1;
      }
    }

    return to_be_corrupted;
  }

  std::vector<int> corruptrows1(std::vector<int> &to_be_corrupted)
  {
    for (auto i = 0; i <= 28;
         ++i) // choose the parameters to corrupt ( how many rows)
    {
      to_be_changed.push_back(random(63)); // choosing 28 casual rows to blacken
    }
    for (int row : to_be_changed)
    {
      int start = 64 * row;
      int end = start + 64;
      for (int i = start; i < end; ++i)
      {
        to_be_corrupted[i] = -1;
      }
    }
    return to_be_corrupted;
  }

  std::vector<int> corruptrows2(std::vector<int> &to_be_corrupted)
  {
    for (auto i = 0; i <= 20;
         ++i) // choose the parameters to corrupt (how many rows). Rows not alligned
    {
      to_be_changed.push_back(random(4032));
    }
    for (int start : to_be_changed)
    {
      std ::fill(to_be_corrupted.begin() + start,
                 to_be_corrupted.begin() + start + 65, 1);
    }
    return to_be_corrupted;
  }

  std::vector<int> corruptcolumns(std::vector<int> &to_be_corrupted)
  {
    for (auto i = 0; i <= 30;
         ++i) // choose the parameters to corrupt (how many columns)
    {
      to_be_changed.push_back(
          random(4095 - (64 * 30))); // in order to avoid last 30 rows
    }
    for (int start : to_be_changed)
    {
      for (int step = 0; step <= 30; ++step)
      {
        to_be_corrupted[start + 64 * step] = 1;
      }
    }

    return to_be_corrupted;
  }

  std::vector<int> corruptdiagonals(std::vector<int> &to_be_corrupted)
  {
    std::vector<int> to_be_changed; // choose the parameters to corrupt (how many diagonals)
    {

      for (auto i = 0; i <= 30; ++i)
      {

        to_be_changed.push_back(random(4095 - (64 * 40))); // to avoid going out of image bonds
      }

      for (int base : to_be_changed)
      {
        for (int offset = 0; offset < 41; ++offset)
        {
          to_be_corrupted[base + 65 * offset] = -1;
        }
      }

      return to_be_corrupted;
    }
  }

  std::vector<int> corrupt(std::vector<int> &to_be_corrupted) // choosing randomly the corrupting method
  {
    int y = random(4);
    if (y == 0)
    {
      corruptrandomly(to_be_corrupted);
    }

    else if (y == 1)
    {
      corruptrows1(to_be_corrupted);
    }
    else if (y == 2)
    {
      corruptrows2(to_be_corrupted);
    }
    else if (y == 3)
    {
      corruptcolumns(to_be_corrupted);
    }
    else if (y == 4)
    {
      corruptdiagonals(to_be_corrupted);
    }
    return to_be_corrupted;
  }

  void printBW(std::vector<int> to_be_printed)
  {
    std::vector<sf::Uint8> newpixels;
    for (auto it = to_be_printed.begin(), end = to_be_printed.end(); it != end;
         ++it)
    {
      if (*it == 1)
      {
        newpixels.push_back(255);
        newpixels.push_back(255);
        newpixels.push_back(255);
        newpixels.push_back(255);
      }
      else
      {
        newpixels.push_back(0);
        newpixels.push_back(0);
        newpixels.push_back(0);
        newpixels.push_back(255);
      }
    }
    sf::Image printing_image;
    printing_image.create(64, 64, newpixels.data());
    sf::Texture printing_texture;
    printing_texture.loadFromImage(
        printing_image);
    sf::Sprite freshsprite(printing_texture);
    sf::RenderWindow window(sf::VideoMode(640, 640), "Forza Bologna");
    window.setView(sf::View(sf::FloatRect(0.f, 0.f, 64.f, 64.f)));
    while (window.isOpen())
    {
      sf::Event event;
      //
      window.clear(sf::Color::White);
      window.draw(freshsprite);
      window.display();

      while (window.pollEvent(event))
      {
        if (event.type == sf::Event::Closed)
          window.close();
      }
    }
  }

  sf::Image image_generator(std::vector<int> inaggiornamento)
  {
    std::vector<sf::Uint8> pixelini;
    for (auto it = inaggiornamento.begin(), end = inaggiornamento.end();
         it != end; ++it)
    {
      if (*it == 1)
      {
        pixelini.push_back(255);
        pixelini.push_back(255);
        pixelini.push_back(255);
        pixelini.push_back(255);
      }
      else
      {
        pixelini.push_back(0);
        pixelini.push_back(0);
        pixelini.push_back(0);
        pixelini.push_back(255);
      }
    }
    sf::Image refreshed_image;
    refreshed_image.create(64, 64, pixelini.data());
    return refreshed_image;
  }

  sf::Texture texture_generator(sf::Image image1)
  {
    sf::Texture refreshed_texture;
    refreshed_texture.loadFromImage(
        image1);
    return refreshed_texture;
  }

  sf::Sprite sprite_generator(sf::Texture texture1)
  {
    sf::Sprite sprite(texture1);
    return sprite;
  }

}