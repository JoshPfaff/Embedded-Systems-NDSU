% Matlab Code 
minE = 9999 
for a = 1:255    
    for b = 1:255       
        N = 10*a*b + 5*a + 4;       
        E = abs(32141.9388 - N);      
        if(E < minE)        
            minE = E;     
            A = a;         
            B = b;          
            [A,B,N]       
        end   
    end 
end