#include "objLists.h"
#include "raylib.h"
#include <iostream>

int score;
SmokeGen SM;
bulController BC;
destController DC;


void destController::playerColl(Player & p){
    if(p.iFrame()) return;
    for(std::size_t i = 0; i<BC.getSize(); i++){
        Bullet *f = BC.getIndex(i);

        if(PlrBullet* s = dynamic_cast<PlrBullet *>(f)){
            s = nullptr;
            continue;
        } else s = nullptr;
        
        if(p.collide(f->getH())) {
            f->destroy();

            p.hurt();
        }
    }
    for(std::size_t i = 0; i<DC.getSize(); i++){
        Destroyable *f = DC.getVec()[i];
        
        if(p.collide(f->getH())) {
            f->destroy();

            p.hurt();
        }
    }

}



void bulController::step(){
    for(std::size_t i = 0; i < BC.getSize(); i++){
        Bullet *e = allBullets[i];

        if(Spiralspread_bullet* k = dynamic_cast<Spiralspread_bullet *>(e)){
            for(std::size_t j = 0; j<BC.getSize(); j++){
                Bullet *f = BC.getIndex(j);

                if(PlrBullet* s = dynamic_cast<PlrBullet *>(f)) s = nullptr;
                else {
                    s = nullptr;
                    continue;
                }

                if(e->getH().intersect(f->getH())) {
                    f->destroy();
                    e->destroy();
                    break;
                }
                f = nullptr;
            }
            k = nullptr;
        }

        if(!e->isActive()) {
            delete allBullets[i];
            allBullets.erase(allBullets.begin() + i);
            if(i >= BC.getSize()) i = BC.getSize()-1;
            if (BC.getSize() == 0) {
                e = nullptr;
                break;
            }
            e = allBullets[i];
        }

        e->step();
        e->draw();

        e=nullptr;
    }
}

void bulController::draw(){
    for(Bullet* i : allBullets){
        i->draw();
    }
}

void bulController::destroy(){
    for(Bullet* e : allBullets){
        delete e;
    }
    allBullets.clear();
}

std::size_t bulController::getSize() const{
    return allBullets.size();
}

Bullet* bulController::getIndex(int i) const{
    return allBullets[i];
}

void bulController::spawnBullet(Vec2 pos, Vec2 dir, int type){
    switch(type){
        case 0:
        allBullets.push_back(new PlrBullet(pos[0],pos[1]-28,dir));
        break;

        case 1:
        allBullets.push_back(new StraightBullet(pos[0],pos[1],dir));
        break;

        case 2:
        allBullets.push_back(new Spiralspread_bullet(pos[0],pos[1],dir));
        break;

        case 3:
        allBullets.push_back(new SpiralBullet(pos[0],pos[1],dir));
        break;

        default:
        break;
    }
}



void starController::gen(){
    static bool s = true;
    const int screenWidth = GetScreenWidth();
    if( s )allStars.push_back(new Star(GetRandomValue(0,screenWidth),-10));
    s = !s;
}

void starController::step(){
    for(std::size_t i = 0; i < allStars.size(); i++){
        Star *e = allStars[i];

        if(!e->isActive()) {
            delete allStars[i];
            allStars.erase(allStars.begin() + i);
            continue;
        }

        e->step();
        e->draw();

        e=nullptr;
    }
}

void starController::draw(){
    for(Star* i : allStars){
        i->draw();
    }
}

void starController::destroy(){
    for(Star* e : allStars){
        delete e;
    }
    allStars.clear();
}





void destController::step(Player & p){
    for(std::size_t i = 0; i < allDestroys.size(); i++){
        Destroyable *e = allDestroys[i];

        if(Follower* s = dynamic_cast<Follower *>(e)){
            s->turnToPoint(p.getPos());
        }


        if(!e->isActive()) {
            delete allDestroys[i];
            allDestroys.erase(allDestroys.begin() + i);
            if(i >= allDestroys.size()) i = allDestroys.size()-1;
            if (allDestroys.size() == 0) {
                e = nullptr;
                break;
            }
            e = allDestroys[i];
        }

        e->step();
        e->draw();

        for(std::size_t j = 0; j<BC.getSize(); j++){
            Bullet *f = BC.getIndex(j);

            if(PlrBullet* s = dynamic_cast<PlrBullet *>(f)) s = nullptr;
            else {
                s = nullptr;
                continue;
            }

            if(f->isActive() && e->collide(f->getH())) {
                f->destroy();

                e->hurt();
                break;
            }
            f = nullptr;
        }

        e=nullptr;
    }
}

int destController::astCount(){
    int a = 0;
    for(Destroyable *d : allDestroys){
        if(Asteroid* s = dynamic_cast<Asteroid *>(d)){
            a++;
            s = nullptr;
        } else s = nullptr;

        if(AstPiece* s = dynamic_cast<AstPiece *>(d)){
            a++;
            s = nullptr;
        } else s = nullptr;

        d=nullptr;
    }

    return a;
}

int destController::shootCount(){
    int a = 0;
    for(Destroyable *d : allDestroys){
        if(Shooters* s = dynamic_cast<Shooters *>(d)){
            a++;
            s = nullptr;
        } else s = nullptr;
    }
    return a;
}

std::size_t destController::getSize() const{
    return allDestroys.size();
}

bool destController::isEmpty() const{
    return allDestroys.empty();
}

std::vector<Destroyable*> & destController::getVec(){
    return allDestroys;
}

void destController::draw(){
    for(Destroyable* i : allDestroys){
        i->draw();
    }
}

void destController::destroy(){
    for(Destroyable* e : allDestroys){
        delete e;
    }
    allDestroys.clear();
}



void waveController::waveStep(){
    int p = 0;
    switch (w){
        case 0:
        waveLatch = false;
        if (t >= 40){
            t = 0;
            w = 1;
        }
        break;
        
        case 1:
        {
            if (t == 1)DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-40));
            if (t == 140){
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(5,9),-40));
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,4),-40));
                t++;
                waveLatch = true;
            }
            if(DC.isEmpty() && t == 141) waveLatch = false;
            if (t == 200){
                t = 0;
                w = 2;
            }
        }
        break;

        case 2:
        {
            if (t==1){
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-40));
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-50));
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-50));
            }
            if (t == 200){
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-40));
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-50));
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-45));
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-50));
                DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-55));
                t++;
                waveLatch = true;
            }
            if(DC.getSize() < 4 && t == 201) waveLatch = false;
            if (t == 220){
                for(int i = 1; i<9; i++) DC.getVec().push_back(new Asteroid(100+64*i,-55));
                t++;
                waveLatch = true;
            }
            if(DC.isEmpty() && t==221) waveLatch = false;
            if (t ==320){
                t = 0;
                w = 3;
            }
        }
        break;

        case 3:
        {
            if(t == 1){
                for(int i = 0; i<6; i++) DC.getVec().push_back(new Asteroid(100+64*i,-55));
                t++;
                waveLatch = true;
            }
            if(DC.getSize() < 5 && t==2) waveLatch = false;
            
            p = 30;
            if(t == p){
                for(int i = 5; i<10; i++) DC.getVec().push_back(new Asteroid(100+64*i,-55));
                t++;
                waveLatch = true;
            }
            if(DC.getSize() < 5 && t==p+1) waveLatch = false;

            p += 30;
            if(t == p){
                for(int i = 3; i<7; i++) DC.getVec().push_back(new Asteroid(100+64*i,-55));
                t++;
                waveLatch = true;
            }
            if(DC.getSize() < 4 && t==p+1) waveLatch = false;
            
            p += 30;
            if(t == p){
                for(int i = 3; i<10; i++) DC.getVec().push_back(new Asteroid(100+64*i,-55));
                t++;
                waveLatch = true;
            }
            if(DC.getSize() < 4 && t==p+1) waveLatch = false;
            
            p += 30;
            if(t == p){
                for(int i = 2; i<8; i++) DC.getVec().push_back(new Asteroid(100+64*i,-55));
                t++;
                waveLatch = true;
            }
            if(DC.getSize() < 4 && t==p+1) waveLatch = false;
            
            p += 50;
            if(t == p){
                for(int i = 0; i<10; i++) DC.getVec().push_back(new Asteroid(100+64*i,-55,true));
                t++;
                waveLatch = true;
            }
            if(DC.isEmpty() && t==p+1) waveLatch = false;

            p += 40;
            if(t == p){
                t = 0;
                w = 4;
            }
        }
        break;

        case 4:
        {
            struct Local{
                static void gen(){
                    int x = GetRandomValue(0,2);
                    int y = GetRandomValue(3,5);
                    int z = GetRandomValue(6,7);
                    int w = GetRandomValue(8,9);
                    for(int i = 0; i<10; i++) {
                        if (i == x || i==y || i == z || i == w) continue;
                        DC.getVec().push_back(new Asteroid(100+64*i,-55,true));
                    }
                }

                static void gen2(){
                    int x = GetRandomValue(0,2);
                    int y = GetRandomValue(3,5);
                    int z = GetRandomValue(6,7);
                    int w = GetRandomValue(8,9);
                    for(int i = 0; i<10; i++) {
                        if (i == x || i==y || i == z || i == w) continue;
                        DC.getVec().push_back(new Asteroid(100+64*i,-55));
                    }
                }
            };

            p = 1;
            if(t == p){
                Local::gen2();
            }

            p += 240;
            if(t == p){
                Local::gen();
            }

            p += 240;
            if(t == p){
                Local::gen2();
            }

            p += 240;
            if(t == p){
                Local::gen();
            }

            p += 240;
            if(t == p){
                Local::gen2();
                t++;
                waveLatch = true;
            }
            if(DC.isEmpty() && t==p+1) waveLatch = false;
            
            p += 80;
            if(t == p){
                t = 0;
                w = 5;
            }
        }
        break;

        case 5:
        {
            p = 1;
            if(t == p){
                for(int i = 0; i<5; i++) DC.getVec().push_back(new BasicShot(100+128*i,(-16)*i-32));
                repLatch = true;
                t++;
                rep = 80;
                repTime = 190;
            }

            if(repLatch && t == p+1){
                if(DC.shootCount() > 0){
                    rep++;
                    if(rep == repTime){
                        rep = 0;
                        DC.getVec().push_back(new Asteroid(100+64*(GetRandomValue(0,9)),-55));
                    }
                } else repLatch = false;
            }

            p += 180;
            if(t == p){
                for(int i = 0; i<5; i++) DC.getVec().push_back(new BasicShot(164+128*i,(-16)*(4-i)-32));
                repLatch = true;
                t++;
                rep = 0;
                repTime = 180;
            }
            if(repLatch && t == p+1){
                if(DC.shootCount() > 0){
                    rep++;
                    if(rep == repTime){
                        rep = 0;
                        DC.getVec().push_back(new Asteroid(100+128*(GetRandomValue(0,4)),-55,true));
                        DC.getVec().push_back(new Asteroid(164+128*(GetRandomValue(0,4)),-55,false));
                    }
                } else repLatch = false;
            }

            p += 20;
            if(t == p){
                t++;
                waveLatch = true;
            }
            if(DC.isEmpty() && t==p+1) waveLatch = false;
            
            p += 100;
            if(t == p){
                t = 0;
                w = 6;
            }
        }
        break;

        case 6:
        {   
            p=1;
            if(t==p){
                for(int i = 0; i<5; i++) DC.getVec().push_back(new Asteroid(100+128*i,-32));
            }

            p+=160;
            if (t==p){
                DC.getVec().push_back(new Follower(100+64*0,-32));
                DC.getVec().push_back(new Follower(100+64*7,-40));
                DC.getVec().push_back(new Follower(100+64*9,-48));
                DC.getVec().push_back(new Follower(100+64*2,-56));
            }

            p+=80;
            if(t==p){
                DC.getVec().push_back(new BasicShot(100+64*4,-32));
                DC.getVec().push_back(new BasicShot(100+64*5,-32-16));
                repLatch = true;
                t++;
                rep = 0;
                repTime = 200;
            }

            if(repLatch && t == p+1){
                if(DC.shootCount() > 0){
                    rep++;
                    if(rep == repTime){
                        rep = 0;
                        DC.getVec().push_back(new Asteroid(100+64*(GetRandomValue(0,9)),-55));
                    }
                } else repLatch = false;
            }

            p += 160;
            if (t==p){
                for(int i = 0; i<10; i++) DC.getVec().push_back(new Asteroid(100+64*i,-32));

                DC.getVec().push_back(new Follower(100+64*0,-64-16*GetRandomValue(0,5)));
                DC.getVec().push_back(new Follower(100+64*1,-64-16*GetRandomValue(0,5)));
                DC.getVec().push_back(new Follower(100+64*3,-64-16*GetRandomValue(0,5)));
                DC.getVec().push_back(new Follower(100+64*6,-64-16*GetRandomValue(0,5)));
                DC.getVec().push_back(new Follower(100+64*8,-64-16*GetRandomValue(0,5)));
                DC.getVec().push_back(new Follower(100+64*9,-64-16*GetRandomValue(0,5)));

                t++;
                waveLatch = true;
                repLatch = true;
                rep = -50;
                repTime = 100;
            }
            if(repLatch && t == p+1){
                if(DC.shootCount() > 0){
                    rep++;
                    if(rep == repTime){
                        rep = 0;
                        DC.getVec().push_back(new Asteroid(100+64*(GetRandomValue(0,9)),-55));
                    }
                } else repLatch = false;
            }

            if(DC.isEmpty() && t==p+1) waveLatch = false;
            
            p += 100;
            if(t == p){
                t = 0;
                w = 7;
            }
        }
        break;

        case 7:
        {
            struct Local{
                static void gen2(){
                    int x = GetRandomValue(0,1);
                    int y = GetRandomValue(2,3);
                    int z = GetRandomValue(4,5);
                    int w = GetRandomValue(6,7);
                    int v = GetRandomValue(8,9);
                    for(int i = 0; i<10; i++) {
                        if (i == x || i==y || i == z || i == w || i==v) continue;
                        DC.getVec().push_back(new Asteroid(100+64*i,-55));
                    }
                }
            };

            p=1;
            if(t==p){
                Local::gen2();
            }

            p+=250;
            if(t==p){
                for(int i = 0; i<10; i++) DC.getVec().push_back(new Follower(100+64*i,(-16)*(9-i)-32));
                repLatch = true;
                t++;
                rep = 100;
                repTime = 180;
            }
            if(repLatch && t == p+1){
                if(DC.shootCount() > 0){
                    rep++;
                    if(rep == repTime){
                        rep = 0;
                        DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,4),-55));
                        DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(5,9),-55));
                    }
                } else repLatch = false;
            }

            p+=250;
            if(t==p){
                for(int i = 0; i<5; i++) DC.getVec().push_back(new Follower(100+128*i,(-16)*(4-i)-32));
                repLatch = true;
                waveLatch = true;
                t++;
                rep = 0;
                repTime = 50;
            }
            if(repLatch && t == p+1){
                if(DC.shootCount() > 0){
                    rep++;
                    if(rep == repTime){
                        rep = 0;
                        DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-55));
                    }
                } else repLatch = false;
            }

            if(DC.isEmpty() && t==p+1) waveLatch = false;
            
            p += 150;
            if(t == p){
                t = 0;
                w = 8;
            }
        }
        break;

        case 8:
        {
            p=1;
            if(t == p){
                DC.getVec().push_back(new BasicShot(100+64*3,-32));
                DC.getVec().push_back(new BasicShot(100+64*6,-32));
                DC.getVec().push_back(new Follower(100+64*0,-32));
                DC.getVec().push_back(new Follower(100+64*9,-32));
                DC.getVec().push_back(new BasicShot(100+64*1,-32));
                DC.getVec().push_back(new BasicShot(100+64*8,-32));
                DC.getVec().push_back(new Asteroid(100+64*2,-32,true));
                DC.getVec().push_back(new Asteroid(100+64*7,-32,true));
            }

            p+=80;
            if(t==p){
                DC.getVec().push_back(new BigShot(100+64*2));
                DC.getVec().push_back(new BigShot(100+64*7));
                waveLatch = true;
                t++;
            }
            if(DC.shootCount() <=2 && t==p+1) waveLatch = false;

            p+=30;
            if(t==p){
                DC.getVec().push_back(new Follower(100+64*9,-64));
                DC.getVec().push_back(new BigShot(100+64*4));
                DC.getVec().push_back(new BigShot(100+64*5));
                DC.getVec().push_back(new Follower(100+64*3,-64));
                repLatch = true;
                waveLatch = true;
                t++;
                rep = 0;
                repTime = 120;
            }
            if(repLatch && t == p+1){
                if(DC.shootCount() > 0){
                    rep++;
                    if(rep == repTime){
                        rep = 0;
                        DC.getVec().push_back(new Asteroid(100+64*GetRandomValue(0,9),-55,true));
                    }
                } else repLatch = false;
            }

            if(DC.isEmpty() && t==p+1) waveLatch = false;
            
            p += 150;
            if(t == p){
                t = 0;
                w = 9;
            }
        }
        break;

        case 9:
        {
            p=1;
            if(t==p){
                for(int i = 0; i<8; i+=2) DC.getVec().push_back(new BigShot(100+64*i));
                for(int i = 0; i<10; i++) DC.getVec().push_back(new Asteroid(100+64*i,-55));
                waveLatch = true;
                t++;
            }
            if(DC.shootCount() <=1 && t==p+1) waveLatch = false;
            p+=30;
            if(t==p){
                for(int i = 1; i<10; i+=2) DC.getVec().push_back(new BigShot(100+64*i));
                waveLatch = true;
                t++;
            }

            if(DC.isEmpty() && BC.getSize()==0 && t==p+1){
                waveLatch = false;
                w = 10;
                t = 0;
            }
        }
        break;

        default:
        break;
    }

    if (!waveLatch && !repLatch) t++;
}

bool waveController::won() const{
    return w == 10;
}

void waveController::reset(){
    t = -10;
    w = 0;
    waveLatch = false;
    repLatch = false;
}

int waveController::getWave() const{
    return w;
}